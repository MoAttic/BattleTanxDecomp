"""F3DEX display lists with the vertices, textures and palettes they load, and viewports.

A block is a display list ending in gSPEndDisplayList, followed by the data its commands address by offset from
the block start. Tile state commands the game patches from may sit between the end and that data, and a 16 colour
palette is followed by a record of a zero word and its colour count. `decode_block` turns every command into named
fields and every addressed range into vertices or texels. `encode_block` writes them back as (offset, bytes) pieces.
Other bytes no command addresses are not written. A chain is blocks laid end to end.
"""
import struct

# Fields of each 64 bit command below its opcode byte, high bits first. A name of None is a field that must be 0.
_BLOCK = (("uls", 12), ("ult", 12), (None, 5), ("tile", 3), ("lrs", 12), ("lrt", 12))
COMMANDS = {
    0x04: ("vtx", (("v0", 8), ("n", 6), ("length", 10), ("address", 32))),
    0xB6: ("clear_geometry", ((None, 24), ("mode", 32))),
    0xB7: ("set_geometry", ((None, 24), ("mode", 32))),
    0xB8: ("end", ((None, 56),)),
    0xB9: ("other_mode_low", ((None, 8), ("shift", 8), ("length", 8), ("data", 32))),
    0xBA: ("other_mode_high", ((None, 8), ("shift", 8), ("length", 8), ("data", 32))),
    0xBB: ("texture", (("extra", 8), (None, 2), ("level", 3), ("tile", 3), ("on", 8), ("s", 16), ("t", 16))),
    0xBF: ("triangle", ((None, 24), ("flag", 8), ("v0", 8), ("v1", 8), ("v2", 8))),
    0xE6: ("load_sync", ((None, 56),)),
    0xE7: ("pipe_sync", ((None, 56),)),
    0xE8: ("tile_sync", ((None, 56),)),
    0xF0: ("load_tlut", ((None, 24), (None, 5), ("tile", 3), ("count", 10), (None, 14))),
    0xF2: ("tile_size", _BLOCK),
    0xF3: ("load_block", _BLOCK),
    0xF5: ("set_tile", (("format", 3), ("size", 2), (None, 1), ("line", 9), ("tmem", 9), (None, 5), ("tile", 3),
                        ("palette", 4), ("cmt", 2), ("maskt", 4), ("shiftt", 4), ("cms", 2), ("masks", 4),
                        ("shifts", 4))),
    0xFA: ("primitive_color", ((None, 8), ("min_level", 8), ("fraction", 8), ("r", 8), ("g", 8), ("b", 8),
                               ("a", 8))),
    0xFC: ("combine", (("a0", 4), ("c0", 5), ("aa0", 3), ("ac0", 3), ("a1", 4), ("c1", 5), ("b0", 4), ("b1", 4),
                       ("aa1", 3), ("ac1", 3), ("d0", 3), ("ab0", 3), ("ad0", 3), ("d1", 3), ("ab1", 3),
                       ("ad1", 3))),
    0xFD: ("texture_image", (("format", 3), ("size", 2), (None, 7), ("width", 12), ("address", 32))),
}
OPCODES = {name: op for op, (name, _) in COMMANDS.items()}
END = OPCODES["end"]
LOAD_TILE_NUMBER = 7

# Channel bit widths of each (format, size) texel.
TEXELS = {
    (0, 2): (5, 5, 5, 1), (0, 3): (8, 8, 8, 8), (2, 0): (4,), (2, 1): (8,), (3, 0): (3, 1), (3, 1): (4, 4),
    (3, 2): (8, 8), (4, 0): (4,), (4, 1): (8,),
}
RGBA16 = (0, 2)
# Commands of the tile state tables after a list's end, and the record after a small palette.
VARIANTS = (OPCODES["set_tile"], OPCODES["tile_size"])
PALETTE_RECORD = ">II"
RECORDED_COLOURS = 16


def _layout(fields):
    bits = sum(width for _, width in fields)
    if bits > 56:
        raise ValueError("command layout is wider than a command")
    return (*fields, (None, 56 - bits))


def decode_command(word):
    """(name, {field: value}) of one 64 bit command."""
    op = word >> 56
    if op not in COMMANDS:
        raise ValueError(f"unknown display list opcode 0x{op:02X}")
    name, fields = COMMANDS[op]
    shift, out = 56, {}
    for field, width in _layout(fields):
        shift -= width
        value = (word >> shift) & ((1 << width) - 1)
        if field is None:
            if value:
                raise ValueError(f"{name} has a reserved bit set")
        else:
            out[field] = value
    return name, out


def encode_command(name, values):
    op = OPCODES[name]
    shift, word = 56, op << 56
    for field, width in _layout(COMMANDS[op][1]):
        shift -= width
        if field is not None:
            if not 0 <= values[field] < (1 << width):
                raise ValueError(f"{name}.{field} does not fit {width} bits")
            word |= values[field] << shift
    return word.to_bytes(8, "big")


def decode_texels(data, texel):
    """The texels of `data` as channel tuples."""
    widths = TEXELS[texel]
    size = sum(widths)
    if size == 4:
        units = [half for byte in data for half in (byte >> 4, byte & 15)]
    else:
        step = size // 8
        if len(data) % step:
            raise ValueError("texture ends inside a texel")
        units = [int.from_bytes(data[i:i + step], "big") for i in range(0, len(data), step)]
    out = []
    for unit in units:
        shift, channels = size, []
        for width in widths:
            shift -= width
            channels.append((unit >> shift) & ((1 << width) - 1))
        out.append(tuple(channels))
    return out


def encode_texels(texels, texel):
    widths = TEXELS[texel]
    size = sum(widths)
    units = []
    for channels in texels:
        unit = 0
        for width, value in zip(widths, channels, strict=True):
            unit = (unit << width) | value
        units.append(unit)
    if size == 4:
        return bytes((units[i] << 4) | units[i + 1] for i in range(0, len(units), 2))
    return b"".join(unit.to_bytes(size // 8, "big") for unit in units)


def decode_vertices(data):
    """Each vertex as (x, y, z, flag, s, t, r, g, b, a)."""
    return list(struct.iter_unpack(">hhhHhh4B", data))


def encode_vertices(vertices):
    return b"".join(struct.pack(">hhhHhh4B", *vertex) for vertex in vertices)


def decode_block(data):
    """(commands, regions) of one block, a region being (offset, "vertices" or a texel format, values)."""
    commands, regions = [], []
    image = pending = None

    def region(offset, size, kind):
        if offset + size > len(data):
            raise ValueError("display list addresses data past its block")
        part = data[offset:offset + size]
        values = decode_vertices(part) if kind == "vertices" else decode_texels(part, kind)
        regions.append((offset, kind, values))

    for at in range(0, len(data) - 7, 8):
        name, values = decode_command(int.from_bytes(data[at:at + 8], "big"))
        commands.append((name, values))
        if name == "end":
            break
        if name == "vtx":
            if values["length"] != 16 * values["n"] - 1:
                raise ValueError("vertex load length does not match its count")
            region(values["address"], 16 * values["n"], "vertices")
        elif name == "texture_image":
            image = values
        elif name == "load_tlut":
            region(image["address"], 2 * (values["count"] + 1), RGBA16)
        elif name == "load_block":
            pending = (image["address"], ((values["lrs"] + 1) * (4 << image["size"]) + 7) // 8)
        elif name == "set_tile" and values["tile"] != LOAD_TILE_NUMBER and pending:
            region(*pending, (values["format"], values["size"]))
            pending = None
    else:
        raise ValueError("display list has no end")
    if pending:
        raise ValueError("texture is loaded and never given a format")
    at = 8 * len(commands)
    limit = min((offset for offset, _, _ in regions if offset >= at), default=len(data))
    while at + 8 <= limit and data[at] in VARIANTS:
        commands.append(decode_command(int.from_bytes(data[at:at + 8], "big")))
        at += 8
    size = struct.calcsize(PALETTE_RECORD)
    for offset, kind, values in list(regions):
        after = offset + 2 * len(values)
        if (kind == RGBA16 and len(values) == RECORDED_COLOURS and after + size <= len(data)
                and struct.unpack_from(PALETTE_RECORD, data, after) == (0, len(values))):
            regions.append((after, "palette_record", len(values)))
    return commands, regions


def encode_region(kind, values):
    if kind == "vertices":
        return encode_vertices(values)
    if kind == "palette_record":
        return struct.pack(PALETTE_RECORD, 0, values)
    return encode_texels(values, kind)


def encode_block(block):
    commands, regions = block
    pieces = [(0, b"".join(encode_command(name, values) for name, values in commands))]
    pieces.extend((offset, encode_region(kind, values)) for offset, kind, values in regions)
    return pieces


def decode_chain(data):
    """[(offset, block)] of blocks laid end to end that fill `data`."""
    chain, at = [], 0
    while at < len(data):
        block = decode_block(data[at:])
        chain.append((at, block))
        at += max(offset + len(part) for offset, part in encode_block(block))
    return chain


def encode_chain(chain):
    return [(start + offset, part) for start, block in chain for offset, part in encode_block(block)]


def decode_viewports(data):
    """Each viewport as its scale and translation, four halfwords each."""
    if len(data) % 16:
        raise ValueError("viewport table ends inside a viewport")
    return [(v[:4], v[4:]) for v in struct.iter_unpack(">8h", data)]


def encode_viewports(viewports):
    return [(0, b"".join(struct.pack(">8h", *scale, *translate) for scale, translate in viewports))]
