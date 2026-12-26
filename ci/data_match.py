"""Match the stated program data layouts with the project compiler.

versions/us/data_layouts.tsv states the address, type, element count and evidence of each program data symbol that no
linked C file defines. Typed C is written from the dump under build/us/data_match, compiled and linked, and every
symbol must equal its ROM bytes. The values and the generated sources stay out of the repository.
"""
import csv
import re
import struct
import subprocess
from dataclasses import dataclass
from pathlib import Path

import pygfxd

LAYOUTS = Path("versions/us/data_layouts.tsv")
ROM = Path("roms/baserom.us.z64")
WORK = Path("build/us/data_match")
RECORD_HEADERS = (
    Path("include/PR/os_vi.h"), Path("include/shared/bt_gfx.h"), Path("include/shared/bt_callback_queue.h"),
    Path("include/shared/bt_span_1000_code_8007c700.h"), Path("include/shared/bt_span_1000_code_8008b1f0.h"),
    Path("include/game/data_records.h"),
)
FUNCTION_POINTER = re.compile(r"[A-Za-z_]\w* \(\s*\*\s*(\w+)\s*\)\s*\([^()]*\)$")
# The data segment's address less its ROM offset.
VRAM_BASE = 0x80070000
COLUMNS = ["vram", "type", "count", "evidence"]
# C type, struct format and byte size of each plain element.
SCALARS = {
    "u8": ("B", 1), "s8": ("b", 1), "u16": ("H", 2), "s16": ("h", 2), "u32": ("I", 4), "s32": ("i", 4),
    "f32": ("f", 4), "f64": ("d", 8),
}
IMAGE = re.compile(r"i4:(\d+)x(\d+)$")
STRING_BYTES = re.compile(rb"[ -~\n\t]*$")


@dataclass(frozen=True)
class Layout:
    vram: int
    type: str
    count: int
    evidence: str


def read_layouts(path):
    with path.open(newline="") as source:
        reader = csv.reader(source, delimiter="\t", quoting=csv.QUOTE_NONE)
        header = next(reader)
        if header != COLUMNS:
            raise ValueError(f"{path}: expected the columns {COLUMNS}")
        layouts = []
        for row in reader:
            vram, kind, count, evidence = row
            if not evidence or int(count) < 1:
                raise ValueError(f"{path}: {vram} needs a count and evidence")
            layouts.append(Layout(int(vram, 16), kind, int(count), evidence))
    return layouts


def records(headers):
    """The struct declarations of the headers: {name: (C type, body)}. A body is read when a layout uses it."""
    found = {}
    for header in headers:
        text = re.sub(r"/\*.*?\*/|//[^\n]*", "", header.read_text(), flags=re.DOTALL)
        for body, name in re.findall(r"typedef struct\s*\w*\s*\{([^{}]*)\}\s*(\w+)\s*;", text):
            found[name] = (name, body)
        for name, body in re.findall(r"(?<!typedef )\bstruct (\w+)\s*\{([^{}]*)\}\s*;", text):
            found[name] = (f"struct {name}", body)
    return found


def fields(body):
    """The (type, name, dimensions) of each field of a struct body."""
    found = []
    for statement in filter(None, (" ".join(part.split()) for part in body.split(";"))):
        pointer = FUNCTION_POINTER.match(statement)
        if pointer:
            found.append(("p", pointer[1], []))
            continue
        match = re.match(r"([A-Za-z_]\w*)\s+(.+)$", statement)
        if not match:
            raise ValueError(f"cannot read the field {statement!r}")
        kind, names = match.groups()
        for name in names.split(","):
            match = re.match(r"\s*(\**)\s*(\w+)((?:\[\d+\])*)\s*$", name)
            if not match:
                raise ValueError(f"cannot read the field {statement!r}")
            stars, field, dimensions = match.groups()
            found.append(("p" if stars else kind, field, [int(n) for n in re.findall(r"\d+", dimensions)]))
    return found


def shape(kind, structs):
    """The size and alignment of one element."""
    if kind == "p":
        return 4, 4
    if kind in SCALARS:
        return SCALARS[kind][1], SCALARS[kind][1]
    if kind not in structs:
        raise ValueError(f"unknown type {kind}")
    size, align = 0, 1
    for field, _, dimensions in fields(structs[kind][1]):
        each, bound = shape(field, structs)
        for length in dimensions:
            each *= length
        size = -(-size // bound) * bound + each
        align = max(align, bound)
    return -(-size // align) * align, align


def unread(kind, structs):
    """The (offset, size) of each field of one element that no code reads, named unread*."""
    if kind not in structs:
        return []
    found, at = [], 0
    for field, name, dimensions in fields(structs[kind][1]):
        size, align = shape(field, structs)
        at = -(-at // align) * align
        length = 1
        for n in dimensions:
            length *= n
        if name.startswith("unread"):
            found.append((at, size * length))
        else:
            found += [(at + size * n + low, width) for n in range(length) for low, width in unread(field, structs)]
        at += size * length
    return found


def counted(layout, size, structs):
    """The address ranges [start, end) of one layout that count as matched: the symbol less its unread fields."""
    ranges, start = [], layout.vram
    each = size // layout.count
    for element in range(layout.count):
        for offset, width in unread(layout.type, structs):
            low = layout.vram + element * each + offset
            if low > start:
                ranges.append([start, low])
            start = low + width
    if layout.vram + size > start:
        ranges.append([start, layout.vram + size])
    return ranges


def number(raw, kind):
    """The C text of one number, which compiles back to the same bytes."""
    fmt = ">" + SCALARS[kind][0]
    value = struct.unpack(fmt, raw)[0]
    if kind not in ("f32", "f64"):
        if kind.startswith("s"):
            return "(-2147483647 - 1)" if value == -0x80000000 else str(value)
        return f"0x{value:X}" + ("U" if kind == "u32" else "")
    for digits in range(1, 18):
        text = f"{value:.{digits}g}"
        if struct.pack(fmt, float(text)) == raw:
            break
    else:
        raise ValueError(f"no {kind} text for {raw.hex()}")
    if not re.fullmatch(r"-?[0-9.]+(e[+-]?[0-9]+)?", text):
        raise ValueError(f"{raw.hex()} is not a finite {kind}")
    if "." not in text and "e" not in text:
        text += ".0"
    return text + ("f" if kind == "f32" else "")


class Renderer:
    """Write the C definition of one layout from the dump and collect the addresses its pointers name."""

    def __init__(self, rom, structs):
        self.rom, self.structs, self.refs = rom, structs, set()

    def pointer(self, offset):
        address = struct.unpack_from(">I", self.rom, offset)[0]
        if not address:
            return "0"
        if not 0x80000000 <= address < 0x80800000:
            raise ValueError(f"{address:08X} at ROM 0x{offset:X} is not an address")
        self.refs.add(address)
        return f"(void *)ref_{address:08X}"

    def value(self, kind, offset):
        if kind == "p":
            return self.pointer(offset)
        if kind in SCALARS:
            return number(self.rom[offset:offset + SCALARS[kind][1]], kind)
        if kind not in self.structs:
            raise ValueError(f"unknown type {kind}")
        items, at = [], 0
        for field, _, dimensions in fields(self.structs[kind][1]):
            size, align = shape(field, self.structs)
            at = -(-at // align) * align
            text, used = self.array(field, offset + at, dimensions)
            items.append(text)
            at += used
        return "{ " + ", ".join(items) + " }"

    def array(self, kind, offset, dimensions):
        if not dimensions:
            return self.value(kind, offset), shape(kind, self.structs)[0]
        items, at = [], 0
        for _ in range(dimensions[0]):
            text, used = self.array(kind, offset + at, dimensions[1:])
            items.append(text)
            at += used
        return "{ " + ", ".join(items) + " }", at

    def definition(self, layout):
        """The C text and the byte size of the symbol."""
        name, offset, kind = f"data_{layout.vram:08X}", layout.vram - VRAM_BASE, layout.type
        image = IMAGE.match(kind)
        if kind == "str":
            end = self.rom.index(b"\0", offset)
            text = self.rom[offset:end]
            if layout.count != 1 or not STRING_BYTES.match(text):
                raise ValueError(f"{layout.vram:08X} is not one printable string")
            escaped = text.decode("ascii").replace("\\", "\\\\").replace('"', '\\"')
            escaped = escaped.replace("\n", "\\n").replace("\t", "\\t")
            return f'char {name}[] = "{escaped}";\n', len(text) + 1
        if kind == "gfx":
            size = 8 * layout.count
            return f"Gfx {name}[] = {{\n{display_list(self.rom[offset:offset + size])}}};\n", size
        if image:
            width, height = int(image[1]), int(image[2])
            row = width // 2
            texels, size = self.array("u8", offset, [layout.count * height, row])
            return f"u8 {name}[{layout.count * height}][{row}] = {texels};\n", size
        values, size = self.array(kind, offset, [layout.count])
        ctype = "void *" if kind == "p" else kind if kind in SCALARS else self.structs[kind][0]
        return f"{ctype} {name}[{layout.count}] = {values};\n", size


def display_list(raw):
    """The static display list macros of F3DEX commands."""
    output = pygfxd.gfxd_output_buffer(bytes(len(raw) * 40 + 256), len(raw) * 40 + 256)

    def one():
        pygfxd.gfxd_puts("    ")
        pygfxd.gfxd_macro_dflt()
        pygfxd.gfxd_puts(",\n")
        return 0

    pygfxd.gfxd_input_buffer(raw)
    pygfxd.gfxd_endian(pygfxd.GfxdEndian.big, 4)
    pygfxd.gfxd_target(pygfxd.gfxd_f3dex)
    pygfxd.gfxd_macro_fn(one)
    pygfxd.gfxd_execute()
    return pygfxd.gfxd_buffer_to_string(output)


def merge(ranges):
    """Sorted ranges with the touching ones joined. Ranges that overlap are refused."""
    joined = []
    for low, high in sorted(ranges):
        if joined and low < joined[-1][1]:
            raise ValueError(f"0x{low:08X} is matched twice")
        if joined and low == joined[-1][1]:
            joined[-1][1] = high
        else:
            joined.append([low, high])
    return joined


def build(source, refs):
    """Compile and link the generated C. Returns {symbol: (offset, size)} and the data bytes."""
    WORK.mkdir(parents=True, exist_ok=True)
    stem = WORK / "data_match"
    c, i, s, o, elf, binary, script = (stem.with_suffix(x) for x in (".c", ".i", ".s", ".o", ".elf", ".bin", ".ld"))
    c.write_text(source)
    subprocess.run(["cpp", "-P", "-undef", "-nostdinc", "-D_LANGUAGE_C", "-D__GNUC__=2", "-DF3DEX_GBI", "-Iinclude",
                    "-I.", str(c), "-o", str(i)], check=True)
    subprocess.run(["tools/gcc-2.7.2-kmc/cc1", "-quiet", "-G0", "-mips3", "-mgp32", "-mfp32", "-O2", str(i), "-o",
                    str(s)], check=True)
    subprocess.run(["tools/abumas/abumas", "asn64", "--as", "mips-linux-gnu-as", "-march=vr4300", "-mabi=32", "-EB",
                    "--no-pad-sections", "-mips3", "-G0", str(s), "-o", str(o)], check=True)
    assigned = "".join(f"ref_{a:08X} = 0x{a:08X};\n" for a in sorted(refs))
    script.write_text(assigned + "SECTIONS { .data 0x80000000 : { *(.data .rodata .rdata) } "
                      "/DISCARD/ : { *(.reginfo .MIPS.abiflags .pdr .gnu.attributes) } }\n")
    subprocess.run(["mips-linux-gnu-ld", "--no-warn-mismatch", "-e", "0", "-T", str(script), str(o), "-o", str(elf)],
                   check=True)
    subprocess.run(["mips-linux-gnu-objcopy", "-O", "binary", "-j", ".data", str(elf), str(binary)], check=True)
    listed = subprocess.run(["mips-linux-gnu-nm", str(elf)], check=True, capture_output=True, text=True).stdout
    symbols = {}
    for line in listed.splitlines():
        address, _, name = line.split()
        if name.startswith("data_"):
            symbols[name] = (int(address, 16) & 0xffffffff) - 0x80000000
    return symbols, binary.read_bytes()


def verify(layouts, sizes, symbols, data, rom):
    """Every symbol holds its ROM bytes and ends before the next one starts."""
    ends = sorted(symbols.values()) + [len(data)]
    following = dict(zip(ends, ends[1:]))
    for layout in layouts:
        name = f"data_{layout.vram:08X}"
        offset, size, start = symbols[name], sizes[name], layout.vram - VRAM_BASE
        if offset + size > following[offset] or data[offset:offset + size] != rom[start:start + size]:
            raise ValueError(f"{name} ({layout.type}) does not match the ROM")


def match():
    """The address ranges [start, end) of the data that the stated layouts compile to."""
    rom = ROM.read_bytes()
    layouts = read_layouts(LAYOUTS)
    renderer = Renderer(rom, records(RECORD_HEADERS))
    definitions, sizes = [], {}
    for layout in layouts:
        text, size = renderer.definition(layout)
        definitions.append(text)
        sizes[f"data_{layout.vram:08X}"] = size
    merge([[a.vram, a.vram + sizes[f"data_{a.vram:08X}"]] for a in layouts])
    ranges = merge([part for a in layouts for part in counted(a, sizes[f"data_{a.vram:08X}"], renderer.structs)])
    head = "#include <ultra64.h>\n"
    head += "".join(f'#include "{header.relative_to("include")}"\n' for header in RECORD_HEADERS)
    head += "".join(f"extern u8 ref_{a:08X}[];\n" for a in sorted(renderer.refs))
    symbols, data = build(head + "".join(definitions), renderer.refs)
    verify(layouts, sizes, symbols, data, rom)
    return ranges
