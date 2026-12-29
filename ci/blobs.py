"""Round trip every known blob of the US ROM and write build/us/blobs-decoded.json for `cakeunbake report`.

config/blobs.toml names where each asset sits. Each one is decoded and encoded again, and only the bytes the
encoder writes are listed, plus the zero alignment between them. A written byte that differs from the ROM stops
the run.
"""
import hashlib
import json
import struct
import tomllib
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

import blob_audio
import blob_data
import blob_gfx
import blob_images
import blob_index
import blob_lzari

TABLE = Path("config/blobs.toml")
ROM = Path("roms/baserom.us.z64")
OUT = Path("build/us/blobs-decoded.json")
SCHEMA = 4
KEYS = ("lzari", "levels", "geometry", "textures", "chains", "viewports", "sequences", "banks", "demos", "containers",
        "fonts", "images", "text", "fill", "texture_sets", "unlisted_images", "remnants", "index")
TEXELS = {"ci4": blob_images.CI4, "ci8": blob_images.CI8, "ia16": blob_images.IA16, "rgba16": blob_gfx.RGBA16}
ALIGNMENT = 16
LEVEL_HEADER = 0x24
MODEL_RECORD = ">IHHII"


def _pieces(kind, data, args):
    """The (offset, bytes) pieces the encoder of `kind` writes for `data`."""
    if kind == "lzari":
        stored = blob_lzari.encode(blob_lzari.decode(data))
        if len(stored) != len(data):
            raise ValueError("stream does not re-encode to its length")
        return [(0, stored)]
    if kind in ("display_list", "material"):
        return blob_gfx.encode_block(blob_gfx.decode_block(data))
    if kind == "chain":
        return blob_gfx.encode_chain(blob_gfx.decode_chain(data))
    if kind == "viewport":
        return blob_gfx.encode_viewports(blob_gfx.decode_viewports(data))
    if kind == "image":
        return blob_images.encode_indexed(blob_images.decode_indexed(data, args))
    if kind == "container":
        return blob_images.encode_container(blob_images.decode_container(data, *args))
    if kind == "font":
        return blob_images.encode_font_container(blob_images.decode_font_container(data))
    if kind == "bank":
        return blob_audio.encode_bank(blob_audio.decode_bank(data))
    if kind == "vadpcm":
        return blob_audio.adpcm_pieces(data, args)
    if kind == "pcm":
        return blob_audio.encode_raw(blob_audio.decode_raw(data))
    if kind == "midi":
        return blob_data.encode_midi(blob_data.decode_midi(data))
    if kind == "demo":
        return blob_data.encode_demo(blob_data.decode_demo(data))
    if kind == "text":
        return blob_data.encode_text(blob_data.decode_text(data))
    if kind == "fill":
        return blob_data.encode_fill(blob_data.decode_fill(data))
    if kind == "remnant":
        return remnant_pieces(len(data), args)
    if kind == "index_words":
        return blob_index.encode_words(blob_index.decode_words(data, args))
    if kind == "index_values":
        return blob_index.encode_values(blob_index.decode_values(data))
    if kind == "index_documents":
        return blob_index.encode_documents(blob_index.decode_documents(data))
    if kind == "index_names":
        return blob_index.encode_names(blob_index.decode_names(data))
    raise ValueError(f"no decoder for {kind}")


def remnant_pieces(size, blocks):
    """The pieces of texture blocks that fall in a copy of `size` bytes. A block is (its offset in the copy, bytes)."""
    pieces = []
    for at, block in blocks:
        for offset, part in blob_gfx.encode_block(blob_gfx.decode_block(block)):
            low, high = max(at + offset, 0), min(at + offset + len(part), size)
            if low < high:
                pieces.append((low, part[low - at - offset:high - at - offset]))
    return pieces


def merge(intervals):
    out = []
    for start, stop in sorted(intervals):
        if out and start <= out[-1][1]:
            out[-1][1] = max(out[-1][1], stop)
        else:
            out.append([start, stop])
    return out


def verify(job):
    """(kind, ROM intervals the encoder reproduced) of one (kind, start, data, args) job."""
    kind, start, data, args = job
    try:
        pieces = _pieces(kind, data, args)
    except (ValueError, struct.error, IndexError, KeyError) as error:
        raise ValueError(f"{kind} at 0x{start:06X} does not decode: {error}") from error
    written = []
    for offset, part in pieces:
        if data[offset:offset + len(part)] != part:
            raise ValueError(f"{kind} at 0x{start:06X} does not re-encode to its ROM bytes at +0x{offset:X}")
        written.append((start + offset, start + offset + len(part)))
    return kind, merge(written)


def padding(rom, results):
    """The zero runs shorter than the alignment that end where the next written bytes begin on an 8 byte address."""
    written = merge(span for _, spans in results for span in spans)
    return "padding", [[low, high] for (_, low), (high, _) in zip(written, written[1:])
                       if high - low < ALIGNMENT and high % 8 == 0 and not any(rom[low:high])]


def read_table(document, rom_size):
    """The US table, refused unless it has exactly the known keys and ordered LZARI spans."""
    if document.get("schema") != SCHEMA:
        raise ValueError(f"{TABLE} has an unknown schema")
    table = document.get("us", {})
    if set(document) != {"schema", "us"} or set(table) != set(KEYS):
        raise ValueError(f"{TABLE} takes exactly these keys under [us]: {', '.join(KEYS)}")
    end = 0
    for start, stop in table["lzari"]:
        if not end <= start < stop <= rom_size:
            raise ValueError(f"{TABLE} span 0x{start:06X} is out of order, overlaps or leaves the ROM")
        end = stop
    return table


def model_records(plain):
    """(texture block, its size, display list, its size) of every model part of a level asset."""
    if len(plain) < LEVEL_HEADER or int.from_bytes(plain[:4], "big") != LEVEL_HEADER:
        raise ValueError("not a level asset")
    offsets = struct.unpack_from(">9I", plain)
    first, last = offsets[6], offsets[7]
    if not first <= last <= len(plain) or (last - first) % struct.calcsize(MODEL_RECORD):
        raise ValueError("level model records are broken")
    return [(key, size, listing, length)
            for key, _, size, listing, length in struct.iter_unpack(MODEL_RECORD, plain[first:last])]


def block_jobs(rom, table, plains):
    """One job per display list block the level assets name."""
    found = {"material": {}, "display_list": {}}
    for plain in plains:
        for texture, texture_size, listing, length in model_records(plain):
            for kind, key, size in (("material", texture, texture_size), ("display_list", listing, length)):
                if found[kind].setdefault(key, size) != size:
                    raise ValueError(f"two level assets give {kind} block 0x{key:X} different sizes")
    jobs = []
    for kind, region in (("material", table["textures"]), ("display_list", table["geometry"])):
        low, high = region
        for key, size in sorted(found[kind].items()):
            if not size or low + key + size > high:
                raise ValueError(f"{kind} block 0x{key:X} leaves its region")
            jobs.append((kind, low + key, rom[low + key:low + key + size], None))
    return jobs


def remnant_jobs(rom, remnants, blocks):
    """One job per older copy of texture blocks, which decodes as the blocks at its source do."""
    jobs = []
    for start, stop, source in remnants:
        held = [(low - source, block) for kind, low, block, _ in blocks
                if kind == "material" and low < source + stop - start and source < low + len(block)]
        if not held:
            raise ValueError(f"the source of the copy at 0x{start:06X} is in no texture block")
        jobs.append(("remnant", start, rom[start:stop], held))
    return jobs


def bank_jobs(rom, banks):
    jobs = []
    for bank in banks:
        start, stop = bank["ctl"]
        low, high = bank["tbl"]
        jobs.append(("bank", start, rom[start:stop], None))
        for base, length, form, book in blob_audio.bank_waves(blob_audio.decode_bank(rom[start:stop])):
            if low + base + length > high:
                raise ValueError(f"wave at 0x{base:X} leaves its sample table")
            data = rom[low + base:low + base + length]
            if form == blob_audio.ADPCM:
                jobs.append(("vadpcm", low + base, data[:length - length % blob_audio.FRAME], book))
            else:
                jobs.append(("pcm", low + base, data[:length - length % 2], None))
    return jobs


def asset_jobs(rom, table):
    """Every job whose place the table states directly."""
    def job(kind, start, stop, args=None):
        return kind, start, rom[start:stop], args

    jobs = [job("viewport", *table["viewports"])]
    jobs += bank_jobs(rom, table["banks"])
    where, count = table["sequences"]["table"], table["sequences"]["count"]
    bounds = [pointer - 0xB0000000 for pointer in struct.unpack_from(f">{count + 1}I", rom, where)]
    jobs += [job("midi", start, stop) for start, stop in zip(bounds, bounds[1:])]
    jobs += [job("demo", start, stop) for start, stop in table["demos"]]
    jobs += [job("chain", start, stop) for start, stop in table["chains"]]
    for key, base in (("containers", 0), ("texture_sets", 4)):
        jobs += [job("container", start, stop, ([TEXELS[k] for k in kinds], base)) for start, stop, kinds in table[key]]
    jobs += [job("font", start, stop) for start, stop in table["fonts"]]
    images = {}
    for group in table["images"]:
        texel = TEXELS[group["format"]]
        for i in range(group["count"]):
            start, stop = struct.unpack_from(">2I", rom, group["table"] + i * group["stride"])
            entry = job("image", start - 0xB0000000, stop - 0xB0000000, texel)
            if images.setdefault(entry[1], entry) != entry:
                raise ValueError(f"two image table rows disagree about 0x{entry[1]:06X}")
    jobs += list(images.values())
    jobs += [job("image", start, stop, TEXELS[texel]) for start, stop, texel in table["unlisted_images"]]
    index = table["index"]
    jobs.append(job("index_words", *index["words"], index["words"][0] - index["first_page"]))
    jobs += [job(f"index_{part}", *index[part]) for part in ("values", "documents", "names")]
    jobs += [job("text", start, stop) for start, stop in table["text"]]
    jobs += [job("fill", start, stop) for start, stop, byte in table["fill"] if set(rom[start:stop]) == {byte}]
    if len([j for j in jobs if j[0] == "fill"]) != len(table["fill"]):
        raise ValueError("a fill span does not hold its byte")
    return jobs


def entries(results):
    """The report rows: adjacent intervals of one kind joined, overlapping ones refused."""
    rows = sorted((start, stop, kind) for kind, spans in results for start, stop in spans)
    out = []
    for start, stop, kind in rows:
        if out and start < out[-1]["end"]:
            raise ValueError(f"{kind} at 0x{start:06X} overlaps {out[-1]['name']}")
        if out and start == out[-1]["end"] and kind == out[-1]["kind"]:
            out[-1]["end"] = stop
        else:
            out.append({"start": start, "end": stop, "name": f"{kind}_{start:06X}", "kind": kind, "exact": True})
    return out


def main():
    rom = ROM.read_bytes()
    build = tomllib.loads(Path("config/build.toml").read_text())
    if hashlib.sha1(rom).hexdigest() != build["version"]["us"]["sha1"]:
        raise ValueError(f"{ROM} is not the US ROM of record")
    table = read_table(tomllib.loads(TABLE.read_text()), len(rom))
    streams = [("lzari", start, rom[start:stop], None) for start, stop in table["lzari"]]
    levels = [blob_lzari.decode(rom[start:stop]) for start, stop in table["lzari"] if start in table["levels"]]
    if len(levels) != len(table["levels"]):
        raise ValueError(f"{TABLE} names a level that is not an LZARI span")
    blocks = block_jobs(rom, table, levels)
    jobs = streams + blocks + remnant_jobs(rom, table["remnants"], blocks) + asset_jobs(rom, table)
    with ProcessPoolExecutor() as pool:
        results = list(pool.map(verify, jobs, chunksize=4))
    rows = entries([*results, padding(rom, results)])
    OUT.parent.mkdir(parents=True, exist_ok=True)
    OUT.write_text(json.dumps(rows, indent=0) + "\n")
    totals = {}
    for row in rows:
        totals[row["kind"]] = totals.get(row["kind"], 0) + row["end"] - row["start"]
    for kind, size in sorted(totals.items(), key=lambda item: -item[1]):
        print(f"blobs: {kind} {size}")
    print(f"blobs: {len(rows)} spans, {sum(totals.values())} bytes round trip")


if __name__ == "__main__":
    main()
