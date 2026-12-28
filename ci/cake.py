"""Feed the mixed compiler US link and mapped source forms to CakeUnbake."""
import argparse
import csv
import json
import re
import subprocess
import sys
import tomllib
from itertools import groupby
from pathlib import Path

import data_match
from cakeunbake import plugin, project, tsv
from cakeunbake.binary.elf import Elf
from cakeunbake.binary.mips import mask_relocated, similarity
from cakeunbake.phase1.link import link_object
from cakeunbake.phase1.load import load_program
from cakeunbake.phase1.model import FUNCTION_COLUMNS, Symbol, Unit, write_symbols, write_units

BUILD = Path("build/us")
VERSION = Path("versions/us")
# Compiler output only. INCLUDE_DATA and INCLUDE_RODATA use suffixed sections (.data.D_x), so raw includes never count.
C_DATA_SECTIONS = {".data", ".rodata", ".rdata", ".sdata"}
MAP_SECTION = re.compile(r"^ (\.\S+)\s+0x([0-9a-f]+)\s+0x([0-9a-f]+)\s+(\S+\.c\.o)$", re.MULTILINE)


def c_data_ranges(link_map, segments):
    """The parts of the data segments [(start, end)] that C definitions placed, read from the GNU ld map."""
    placed = link_map.partition("Linker script and memory map")[2]
    if not placed:
        raise ValueError("the link map has no memory map")
    ranges = []
    for name, address, size, _ in MAP_SECTION.findall(placed):
        for start, end in segments:
            low = max(int(address, 16), start)
            high = min(int(address, 16) + int(size, 16), end)
            if name in C_DATA_SECTIONS and low < high:
                ranges.append([low, high])
    return sorted(ranges)


def data_segments():
    """The address ranges of the segments cakeunbake.toml names as data."""
    config = tomllib.loads(Path("cakeunbake.toml").read_text())
    return [(s["vram"], s["vram"] + s["end"] - s["rom"]) for s in config["version"][0]["segment"] if not s.get("code", True)]


def draft_scores(rows, addresses):
    """Compare guarded objects at their mapped addresses, without linking them into the ROM."""
    config = project.load(Path.cwd())
    program = load_program(plugin.load(config.console), config.versions[0])
    drafts = {row["module"] for row in rows if row["body"] == "draft"}
    objects = {path: Path("build/nmraw/us") / (path + ".o") for path in sorted(drafts)}
    if objects:
        subprocess.run(["make", "NM_DEFINE=NON_MATCHING", "TEXTSIZE=", *objects.values()], check=True)
    scores = {}
    for path, obj in objects.items():
        placed = link_object(Elf.parse(obj.read_bytes()), addresses, program)
        for row in rows:
            if row["module"] != path or row["body"] != "draft":
                continue
            name = row["symbol"]
            fn = placed.functions[name]
            original = program.read(int(row["vram"], 16), int(row["bytes"]))
            actual = fn.data
            if fn.unresolved:
                actual = mask_relocated(actual, fn.relocated, program.little)
                original = mask_relocated(original, fn.relocated, program.little)
            if not fn.unresolved and actual == original:
                print("Promotion candidate", name, flush=True)
            scores[name] = min(0.999, similarity(actual, original, program.little))
    return scores


def classify(row, text, addresses, scores):
    name, form = row["symbol"], row["body"]
    if addresses.get(name) != int(row["vram"], 16):
        raise ValueError(f"{name} does not link at {row['vram']}")
    included = re.search(r'INCLUDE_ASM\([^,]+,\s*' + re.escape(name) + r'\s*\)', text)
    if bool(included) != (form in ("asm", "draft")):
        raise ValueError(f"{name} disagrees with MODULES.tsv")
    if form == "draft":
        if not re.search(r'\b' + re.escape(name) + r'\s*\(', text):
            raise ValueError(f"missing draft for {name}")
        return "fuzzy", scores[name]
    if form == "asm":
        return "unmatched", 0
    if form not in ("C", "sdk"):
        raise ValueError(f"unknown source form {form}")
    return "exact", 1


def defined_functions(module):
    obj = Elf.parse((BUILD / (module + ".o")).read_bytes())
    return {symbol.name for symbol in obj.symbols() if symbol.shndx}


def promote(rows, requests):
    drafts = {row["symbol"]: row for row in rows if row["body"] == "draft"}
    # A split translation unit is in the link before it enters the source ledger.
    objects = set((BUILD / "objs.mk").read_text().split()) if requests else set()
    changes = {}
    for request in requests:
        name, moved, path = request.partition("=")
        if name not in drafts or name in changes:
            raise ValueError(f"expected a unique draft function: {name}")
        module = path if moved else drafts[name]["module"]
        if str(BUILD / (module + ".o")) not in objects:
            raise ValueError(f"module is not in the US link: {module}")
        if name not in defined_functions(module):
            raise ValueError(f"{module} does not define {name}")
        changes[name] = module
    for name, path in changes.items():
        drafts[name].update(body="C", module=path)


def move_c_functions(rows, requests):
    """Reassign existing C functions after a translation unit split without changing credit."""
    functions = {row["symbol"]: row for row in rows if row["body"] == "C"}
    objects = set((BUILD / "objs.mk").read_text().split()) if requests else set()
    changes = {}
    for request in requests:
        name, _, module = request.partition("=")
        if name not in functions or name in changes or functions[name]["module"] == module:
            raise ValueError(f"expected a unique C function moving to a new module: {name}")
        if str(BUILD / (module + ".o")) not in objects or name not in defined_functions(module):
            raise ValueError(f"{module} must define {name} in the US link")
        changes[name] = module
    for name, module in changes.items():
        functions[name]["module"] = module


def read_map(names, moves):
    ledger = Path("docs/Artifacts/MODULES.tsv")
    with ledger.open() as source:
        rows = list(csv.DictReader(source, delimiter="\t"))
    move_c_functions(rows, moves)
    promote(rows, names)
    linked = Elf.parse((BUILD / "BattleTanx.elf").read_bytes())
    addresses = {s.name: s.value for s in linked.symbols() if s.shndx and s.name}
    scores = draft_scores(rows, addresses)
    units, symbols, functions = [], [], []
    for module, group in groupby(rows, key=lambda row: row["module"]):
        text = Path(module).read_text()
        path = module.removeprefix("src/")
        members = list(group)
        start = int(members[0]["vram"], 16)
        for row in members:
            address = int(row["vram"], 16)
            size = int(row["bytes"])
            name, form = row["symbol"], row["body"]
            if address != int(row["rom"], 16) + 0x80070000:
                raise ValueError(name)
            if form == "fragment":
                continue
            symbols.append(Symbol(name, address, size, "func", path))
            state, score = classify(row, text, addresses, scores)
            functions.append((name, row["vram"], size, path, state, score, module, form))
        units.append(Unit(path, "main", start, address + size, "code"))
    if len(symbols) != 1739 or len(set(s.address for s in symbols)) != 1739:
        raise ValueError("unexpected US function boundaries")
    if names or moves:
        with ledger.open("w", newline="") as output:
            writer = csv.DictWriter(output, rows[0].keys(), delimiter="\t", lineterminator="\n")
            writer.writeheader()
            writer.writerows(rows)
    write_units(VERSION, units)
    write_symbols(VERSION, symbols)
    tsv.write(BUILD / "functions.tsv", FUNCTION_COLUMNS, functions)
    linked_data = c_data_ranges((BUILD / "BattleTanx.map").read_text(), data_segments())
    exact = data_match.merge(linked_data + data_match.match())
    (BUILD / "data-exact.json").write_text(json.dumps(exact) + "\n")


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--promote", nargs="+", default=[], metavar="SYMBOL[=MODULE]",
                        help="record drafts converted to C after ROM verification")
    parser.add_argument("--move", nargs="+", default=[], metavar="SYMBOL=MODULE",
                        help="record existing C functions moved to a split module")
    args = parser.parse_args()
    names, moves = args.promote, args.move
    subprocess.run(["make", "check"], check=True)
    image = BUILD / "us.z64"
    if image.is_symlink() or image.exists():
        if not image.samefile(BUILD / "BattleTanx.z64"):
            raise ValueError(f"{image} is not the matching link")
    else:
        image.symlink_to("BattleTanx.z64")
    for args in [("verify",), ("dig",)]:
        subprocess.run(["cakeunbake", *args], check=True)
    read_map(names, moves)
    subprocess.run([sys.executable, "-B", "ci/blobs.py"], check=True)
    for args in [("recipe", "status"), ("report",), ("spec",), ("phase",)]:
        subprocess.run(["cakeunbake", *args], check=True)
    raise SystemExit(subprocess.call(["cakeunbake", "lint"]))


if __name__ == "__main__":
    main()
