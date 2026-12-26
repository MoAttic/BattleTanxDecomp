"""Colour indexed images, offset containers of them and the bitmap fonts.

Every `decode_*` takes the stored bytes and every `encode_*` returns (offset, bytes) pieces rebuilt from the
decoded values. Widths and heights come from the game's own tables and draw calls.
"""
import struct

import blob_gfx

CI4 = (2, 0)
CI8 = (2, 1)
IA8 = (3, 1)
IA16 = (3, 2)
PALETTES = {CI4: 16, CI8: 256}


def _pixel_bytes(texel, count):
    bits = count * sum(blob_gfx.TEXELS[texel])
    return (bits + 7) // 8


def decode_indexed(data, texel, count=None):
    """(palette, indices) of a palette followed by `count` indices, or by indices up to the end of `data`."""
    head = 2 * PALETTES[texel]
    size = len(data) - head if count is None else _pixel_bytes(texel, count)
    if size <= 0 or head + size > len(data):
        raise ValueError("indexed image does not fit its bytes")
    palette = blob_gfx.decode_texels(data[:head], blob_gfx.RGBA16)
    return texel, palette, blob_gfx.decode_texels(data[head:head + size], texel)


def encode_indexed(image):
    texel, palette, indices = image
    return [(0, blob_gfx.encode_texels(palette, blob_gfx.RGBA16) + blob_gfx.encode_texels(indices, texel))]


def decode_container(data, kinds):
    """A count, that many offsets, then the images. `kinds` names the texel format of each image."""
    count = int.from_bytes(data[:4], "big")
    if count != len(kinds):
        raise ValueError(f"container has {count} entries, not {len(kinds)}")
    offsets = list(struct.unpack_from(f">{count}I", data, 4))
    bounds = [*offsets, len(data)]
    if offsets[0] < 4 + 4 * count or bounds != sorted(set(bounds)):
        raise ValueError("container offsets are not ascending past the header")
    entries = []
    for start, stop, texel in zip(bounds, bounds[1:], kinds):
        part = data[start:stop]
        if texel in PALETTES:
            entries.append(decode_indexed(part, texel))
        else:
            entries.append((texel, None, blob_gfx.decode_texels(part, texel)))
    return offsets, entries


def encode_container(container):
    offsets, entries = container
    pieces = [(0, struct.pack(f">I{len(offsets)}I", len(offsets), *offsets))]
    for offset, entry in zip(offsets, entries):
        texel, palette, values = entry
        if palette is None:
            pieces.append((offset, blob_gfx.encode_texels(values, texel)))
        else:
            pieces.append((offset, encode_indexed(entry)[0][1]))
    return pieces


def decode_font(data):
    """A header, a character to glyph map, the glyph records and an IA8 sheet."""
    header = struct.unpack_from(">6i", data)
    glyphs, width, height, sheet = header[0], header[3], header[4], header[5]
    if not (0 < glyphs < 255 and width > 0 and height > 0 and 0x98 + 4 * glyphs <= sheet):
        raise ValueError("not a font header")
    if sheet + width * height > len(data):
        raise ValueError("font sheet leaves its bytes")
    mapping = list(data[0x18:0x98])
    records = list(struct.iter_unpack(">4B", data[0x98:0x98 + 4 * glyphs]))
    return header, mapping, records, blob_gfx.decode_texels(data[sheet:sheet + width * height], IA8)


def encode_font(font):
    header, mapping, records, texels = font
    head = struct.pack(">6i", *header) + bytes(mapping) + b"".join(struct.pack(">4B", *r) for r in records)
    return [(0, head), (header[5], blob_gfx.encode_texels(texels, IA8))]


def decode_font_container(data):
    count = int.from_bytes(data[:4], "big")
    offsets = list(struct.unpack_from(f">{count}I", data, 4))
    bounds = [*offsets, len(data)]
    if not count or offsets[0] < 4 + 4 * count or bounds != sorted(set(bounds)):
        raise ValueError("font offsets are not ascending past the header")
    return offsets, [decode_font(data[start:stop]) for start, stop in zip(bounds, bounds[1:])]


def encode_font_container(container):
    offsets, fonts = container
    pieces = [(0, struct.pack(f">I{len(offsets)}I", len(offsets), *offsets))]
    for offset, font in zip(offsets, fonts):
        pieces.extend((offset + at, part) for at, part in encode_font(font))
    return pieces
