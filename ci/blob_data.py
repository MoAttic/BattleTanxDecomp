"""MIDI sequences, demo recordings, the hidden credit string and the erased tail of the cartridge."""
import math
import struct
from dataclasses import dataclass

DEMO_HEADER = ">6i"
DEMO_EVENT = ">hBBii"
# Data bytes of each channel message, by its high nibble.
CHANNEL_SIZES = {0x8: 2, 0x9: 2, 0xA: 2, 0xB: 2, 0xC: 1, 0xD: 1, 0xE: 2}


def _varlen(data, at):
    value = 0
    for count in range(4):
        byte = data[at + count]
        value = (value << 7) | (byte & 127)
        if byte < 128:
            return value, at + count + 1
    raise ValueError("MIDI length runs over four bytes")


def _pack_varlen(value):
    out = [value & 127]
    while value > 127:
        value >>= 7
        out.append(128 | (value & 127))
    return bytes(reversed(out))


def decode_midi(data):
    """(format, division, tracks), each event a (delta, status is written, status, meta type, payload)."""
    magic, size, form, count, division = struct.unpack_from(">4sIHHH", data)
    if magic != b"MThd" or size != 6:
        raise ValueError("not a MIDI file")
    at, tracks = 14, []
    for _ in range(count):
        magic, size = struct.unpack_from(">4sI", data, at)
        at += 8
        stop = at + size
        if magic != b"MTrk" or stop > len(data):
            raise ValueError("MIDI track is broken")
        events, running = [], 0
        while at < stop:
            delta, at = _varlen(data, at)
            written = data[at] >= 128
            status = data[at] if written else running
            at += written
            meta = None
            if status in (0xF0, 0xF7, 0xFF):
                if status == 0xFF:
                    meta = data[at]
                    at += 1
                size, at = _varlen(data, at)
                running = 0
            elif status >> 4 in CHANNEL_SIZES:
                size = CHANNEL_SIZES[status >> 4]
                running = status
            else:
                raise ValueError(f"unknown MIDI status 0x{status:02X}")
            events.append((delta, written, status, meta, list(data[at:at + size])))
            at += size
        if at != stop:
            raise ValueError("MIDI event crosses its track end")
        tracks.append(events)
    return form, division, tracks


def encode_midi(song):
    form, division, tracks = song
    out = bytearray(struct.pack(">4sIHHH", b"MThd", 6, form, len(tracks), division))
    for events in tracks:
        body = bytearray()
        for delta, written, status, meta, payload in events:
            body += _pack_varlen(delta)
            if written:
                body.append(status)
            if meta is not None:
                body.append(meta)
            if status >= 0xF0:
                body += _pack_varlen(len(payload))
            body += bytes(payload)
        out += struct.pack(">4sI", b"MTrk", len(body)) + body
    return [(0, bytes(out))]


@dataclass(frozen=True)
class NaN:
    """A not-a-number float by its bit pattern, which a Python float does not keep."""
    bits: int


def decode_floats(data, at, count):
    values = struct.unpack_from(f">{count}f", data, at)
    return [NaN(int.from_bytes(data[at + 4 * i:at + 4 * i + 4], "big")) if math.isnan(value) else value
            for i, value in enumerate(values)]


def encode_floats(values):
    return b"".join(value.bits.to_bytes(4, "big") if isinstance(value, NaN) else struct.pack(">f", value)
                    for value in values)


def decode_demo(data):
    """(header, frames of floats, events). A frame is a 4 by 3 camera matrix and one vector per object."""
    header = struct.unpack_from(DEMO_HEADER, data)
    frames, objects, events = header[0], header[1], header[3]
    if not (0 < frames < 0x4000 and 0 <= objects < 256 and 0 <= events < 0x4000):
        raise ValueError("not a demo header")
    floats = 12 + 3 * objects
    at = struct.calcsize(DEMO_HEADER)
    rows = []
    for _ in range(frames):
        rows.append(decode_floats(data, at, floats))
        at += 4 * floats
    size = struct.calcsize(DEMO_EVENT)
    return header, rows, [struct.unpack_from(DEMO_EVENT, data, at + i * size) for i in range(events)]


def encode_demo(demo):
    header, rows, events = demo
    out = struct.pack(DEMO_HEADER, *header)
    out += b"".join(encode_floats(row) for row in rows)
    out += b"".join(struct.pack(DEMO_EVENT, *event) for event in events)
    return [(0, out)]


def decode_text(data):
    text = data.rstrip(b"\0").decode("ascii")
    if not text.isprintable():
        raise ValueError("not a printable string")
    return text, len(data)


def encode_text(value):
    text, size = value
    return [(0, text.encode("ascii").ljust(size, b"\0"))]


def decode_fill(data):
    if not data or data.count(data[0]) != len(data):
        raise ValueError("not one repeated byte")
    return data[0], len(data)


def encode_fill(value):
    byte, size = value
    return [(0, bytes([byte]) * size)]
