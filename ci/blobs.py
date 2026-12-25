"""Round trip every listed blob of the US ROM and write build/us/blobs-decoded.json for `cakeunbake report`.

A span is listed only when its re-encoding equals the ROM bytes. Any difference stops the run.
"""
import hashlib
import json
import tomllib
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

import blob_lzari

TABLE = Path("config/blobs.toml")
ROM = Path("roms/baserom.us.z64")
OUT = Path("build/us/blobs-decoded.json")


def verify(span):
    """The report entry of one (start, stream) pair, or ValueError when it does not round trip."""
    start, stored = span
    if blob_lzari.encode(blob_lzari.decode(stored)) != stored:
        raise ValueError(f"blob at 0x{start:06X} does not re-encode to its ROM bytes")
    return {"start": start, "end": start + len(stored), "name": f"lzari_{start:06X}", "kind": "lzari", "exact": True}


def read_spans(table, rom_size):
    if table.get("schema") != 1:
        raise ValueError(f"{TABLE} has an unknown schema")
    spans = table["lzari"]["us"]
    end = 0
    for start, stop in spans:
        if not end <= start < stop <= rom_size:
            raise ValueError(f"{TABLE} span 0x{start:06X} is out of order, overlaps or leaves the ROM")
        end = stop
    return spans


def main():
    rom = ROM.read_bytes()
    build = tomllib.loads(Path("config/build.toml").read_text())
    if hashlib.sha1(rom).hexdigest() != build["version"]["us"]["sha1"]:
        raise ValueError(f"{ROM} is not the US ROM of record")
    spans = read_spans(tomllib.loads(TABLE.read_text()), len(rom))
    with ProcessPoolExecutor() as pool:
        entries = list(pool.map(verify, [(start, rom[start:stop]) for start, stop in spans]))
    OUT.parent.mkdir(parents=True, exist_ok=True)
    OUT.write_text(json.dumps(entries, indent=0) + "\n")
    print(f"blobs: {len(entries)} spans, {sum(e['end'] - e['start'] for e in entries)} bytes round trip")


if __name__ == "__main__":
    main()
