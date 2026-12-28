"""libaudio sound banks (the .ctl files) and the VADPCM sample tables they describe (the .tbl files).

A bank is read into its records, each kept at its offset, and written back record by record. A wave is read into
its samples plus the predictor and scale of every frame, and each frame is coded again from those samples.
"""
import struct

ADPCM, RAW16 = 0, 1
FRAME = 9
SAMPLES = 16

BANK_FILE = ">hH"
BANK = ">hBBiI"
INSTRUMENT = ">12Bhh"
SOUND = ">IIIBBBx"
ENVELOPE = ">iiiBBxx"
KEYMAP = ">5Bb"
WAVE = ">IiBBHII"
RAW_LOOP = ">III"
ADPCM_LOOP = ">III16h"


def decode_bank(data):
    """{offset: (kind, values)} of every record the bank file reaches."""
    records = {}

    def read(kind, form, at):
        values = struct.unpack_from(form, data, at)
        return list(values), at + struct.calcsize(form)

    def visit(kind, at, handler):
        if at in records:
            if records[at][0] != kind:
                raise ValueError(f"bank offset 0x{at:X} is both a {records[at][0]} and a {kind}")
            return
        records[at] = (kind, None)
        records[at] = (kind, handler(at))

    def pointers(at, count):
        return list(struct.unpack_from(f">{count}I", data, at))

    def book(at):
        order, count = struct.unpack_from(">ii", data, at)
        if order != 2 or not 0 < count <= 16:
            raise ValueError(f"unexpected ADPCM book {order} by {count}")
        return [order, count, *struct.unpack_from(f">{order * count * 8}h", data, at + 8)]

    def wave(at):
        values, _ = read("wave", WAVE, at)
        base, length, kind, flags, pad, loop, table = values
        if kind == ADPCM:
            if loop:
                visit("adpcm_loop", loop, lambda a: read("adpcm_loop", ADPCM_LOOP, a)[0])
            visit("book", table, book)
        elif kind == RAW16:
            if table:
                raise ValueError("raw wave with a book")
            if loop:
                visit("raw_loop", loop, lambda a: read("raw_loop", RAW_LOOP, a)[0])
        else:
            raise ValueError(f"unknown wave type {kind}")
        if flags or pad:
            raise ValueError("wave table is already patched or padded with junk")
        return values

    def sound(at):
        values, _ = read("sound", SOUND, at)
        envelope, keymap, table = values[:3]
        visit("envelope", envelope, lambda a: read("envelope", ENVELOPE, a)[0])
        visit("keymap", keymap, lambda a: read("keymap", KEYMAP, a)[0])
        visit("wave", table, wave)
        return values

    def instrument(at):
        values, end = read("instrument", INSTRUMENT, at)
        sounds = pointers(end, values[-1])
        for target in sounds:
            visit("sound", target, sound)
        return values + sounds

    def bank(at):
        values, end = read("bank", BANK, at)
        instruments = pointers(end, values[0])
        for target in [values[4], *instruments]:
            if target:
                visit("instrument", target, instrument)
        return values + instruments

    def bank_file(at):
        values, end = read("file", BANK_FILE, at)
        if values[0] != 0x4231:
            raise ValueError("not a B1 bank file")
        banks = pointers(end, values[1])
        for target in banks:
            visit("bank", target, bank)
        return values + banks

    visit("file", 0, bank_file)
    return records


def encode_bank(records):
    forms = {"envelope": ENVELOPE, "keymap": KEYMAP, "wave": WAVE, "sound": SOUND, "raw_loop": RAW_LOOP,
             "adpcm_loop": ADPCM_LOOP}
    heads = {"file": (BANK_FILE, 2), "bank": (BANK, 5), "instrument": (INSTRUMENT, 14)}
    pieces = []
    for at, (kind, values) in sorted(records.items()):
        if kind in forms:
            part = struct.pack(forms[kind], *values)
        elif kind == "book":
            part = struct.pack(f">ii{len(values) - 2}h", *values)
        else:
            form, fixed = heads[kind]
            tail = values[fixed:]
            part = struct.pack(form, *values[:fixed]) + struct.pack(f">{len(tail)}I", *tail)
        pieces.append((at, part))
    return pieces


def bank_waves(records):
    """Sorted (base, length, type, book) of every wave of a decoded bank; book is None for raw waves."""
    waves = {}
    for kind, values in records.values():
        if kind != "wave":
            continue
        base, length, form, _, _, _, table = values
        book = tuple(records[table][1]) if form == ADPCM else None
        if waves.setdefault(base, (base, length, form, book)) != (base, length, form, book):
            raise ValueError(f"two waves at 0x{base:X} disagree")
    return [waves[base] for base in sorted(waves)]


def _predict(book, predictor, history, residuals, index):
    """The book terms of one sample, before its own residual, with 11 fraction bits."""
    at = 2 + predictor * 16
    total = book[at + index] * history[0] + book[at + 8 + index] * history[1]
    for j in range(index):
        total += book[at + 8 + index - 1 - j] * residuals[j]
    return total >> 11


def _saturate(value):
    return max(-32768, min(32767, value))


def decode_wave(data, book):
    """([(scale, predictor) per frame], samples) of ADPCM frames.

    A sample is the synthesis sum before the 16 bit saturation, so playback hears it saturated while the stored
    residual stays recoverable from it.
    """
    if len(data) % FRAME:
        raise ValueError("wave ends inside a frame")
    headers, samples = [], []
    history = [0, 0]
    for at in range(0, len(data), FRAME):
        scale, predictor = data[at] >> 4, data[at] & 15
        if scale > 12 or predictor >= book[1]:
            raise ValueError("frame header outside the book")
        headers.append((scale, predictor))
        nibbles = [half for byte in data[at + 1:at + FRAME] for half in (byte >> 4, byte & 15)]
        for half in (0, 8):
            residuals = [(n - 16 if n > 7 else n) << scale for n in nibbles[half:half + 8]]
            out = []
            for i in range(8):
                out.append(_predict(book, predictor, history, residuals, i) + residuals[i])
            samples.extend(out)
            history = [_saturate(value) for value in out[-2:]]
    return headers, samples


def encode_wave(headers, samples, book):
    """The frames as bytes. A sample its frame's scale cannot reach is refused."""
    frames = []
    history = [0, 0]
    for number, (scale, predictor) in enumerate(headers):
        nibbles = []
        for half in (0, 8):
            out = samples[number * SAMPLES + half:number * SAMPLES + half + 8]
            residuals = []
            for i, value in enumerate(out):
                residual = value - _predict(book, predictor, history, residuals, i)
                step, rest = divmod(residual, 1 << scale)
                if rest or not -8 <= step <= 7:
                    raise ValueError(f"sample {value} of frame {number} is out of reach of scale {scale}")
                residuals.append(residual)
                nibbles.append(step & 15)
            history = [_saturate(value) for value in out[-2:]]
        packed = bytes((nibbles[i] << 4) | nibbles[i + 1] for i in range(0, SAMPLES, 2))
        frames.append(bytes([(scale << 4) | predictor]) + packed)
    return b"".join(frames)


def adpcm_pieces(data, book):
    headers, samples = decode_wave(data, book)
    return [(0, encode_wave(headers, samples, book))]


def decode_raw(data):
    return list(struct.unpack(f">{len(data) // 2}h", data))


def encode_raw(samples):
    return [(0, struct.pack(f">{len(samples)}h", *samples))]
