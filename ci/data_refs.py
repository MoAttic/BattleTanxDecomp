"""Find which addresses each instruction reads, writes or takes, and check the layout evidence that names one.

A register holds a high half from lui, or a full address after addiu or ori, only until an instruction writes it
again. An add with one such source keeps it, so an indexed access reports its base. The scan is linear and starts
over at each function, so it can miss a reference that arrives over a branch. It never carries a register past a
write.
"""
import collections
import csv
import re
import struct
from pathlib import Path

SYMBOLS = Path("versions/us/symbols.tsv")
# The ROM offsets of the code, the boot entry and the main span, and the code address less its ROM offset. The bytes
# between them are program data, which must never be read as instructions.
CODE = ((0x1000, 0x1040), (0x6000, 0xB5550))
VRAM_BASE = 0x80070000
ACCESS = {
    0x20: ("lb", 1), 0x21: ("lh", 2), 0x22: ("lwl", None), 0x23: ("lw", 4), 0x24: ("lbu", 1), 0x25: ("lhu", 2),
    0x26: ("lwr", None), 0x28: ("sb", 1), 0x29: ("sh", 2), 0x2A: ("swl", None), 0x2B: ("sw", 4),
    0x2E: ("swr", None), 0x31: ("lwc1", 4), 0x35: ("ldc1", 8), 0x37: ("ld", 8), 0x39: ("swc1", 4),
    0x3D: ("sdc1", 8), 0x3F: ("sd", 8),
}
WIDTHS = {name: width for name, width in ACCESS.values() if width}
# Opcodes that write the general register rt: immediates and loads.
WRITES_RT = {0x0A, 0x0B, 0x0C, 0x0E, 0x18, 0x1A, 0x1B, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x30, 0x34,
             0x37, 0x38}
# SPECIAL functions that write no general register.
NO_RD = {0x08, 0x0C, 0x0D, 0x0F, 0x11, 0x13, 0x18, 0x19, 0x1A, 0x1B}
CALLER_SAVED = (*range(1, 16), 24, 25, 31)
ACCESS_EVIDENCE = re.compile(r"every access \((\w+) at ([0-9A-F]{8})\) has this width$")
ADDRESS_EVIDENCE = re.compile(r"code at ([0-9A-F]{8}) takes its address")
COPY_EVIDENCE = re.compile(r"code at ([0-9A-F]{8}) takes its address and copies these (\d+) bytes$")
POINTER_EVIDENCE = re.compile(r"the pointer at ([0-9A-F]{8}) names it")
UNREAD_EVIDENCE = re.compile(r"no reader is known, ")
ADDIU, LW, BNE = 0x09, 0x23, 0x05


def function_starts(path=SYMBOLS):
    with path.open(newline="") as source:
        return {int(row["address"], 16) for row in csv.DictReader(source, delimiter="\t") if row["kind"] == "func"}


def signed(value):
    return value - 0x10000 if value & 0x8000 else value


def scan(code, start, starts):
    """The references of the code at address start: {address: [(instruction address, mnemonic)]}."""
    found = collections.defaultdict(list)
    held, after_delay_slot = {}, False
    for index, (word,) in enumerate(struct.iter_unpack(">I", code)):
        pc = start + 4 * index
        if pc in starts:
            held, after_delay_slot = {}, False
        op, rs, rt, rd = word >> 26, (word >> 21) & 31, (word >> 16) & 31, (word >> 11) & 31
        low, function = word & 0xFFFF, word & 63
        returns, after_delay_slot = after_delay_slot, False
        if op == 0x0F:
            held[rt] = low << 16
        elif op in (0x08, 0x09, 0x19, 0x0D):
            if rs in held:
                value = held[rs] | low if op == 0x0D else (held[rs] + signed(low)) & 0xFFFFFFFF
                found[value].append((pc, "ori" if op == 0x0D else "addiu"))
                held[rt] = value
            else:
                held.pop(rt, None)
        elif op in ACCESS:
            if rs in held:
                found[(held[rs] + signed(low)) & 0xFFFFFFFF].append((pc, ACCESS[op][0]))
            if op in WRITES_RT:
                held.pop(rt, None)
        elif op == 0 and word:
            if function in (0x21, 0x25, 0x2D):
                sources = [held[register] for register in (rs, rt) if register in held]
                if len(sources) == 1:
                    held[rd] = sources[0]
                else:
                    held.pop(rd, None)
            elif function not in NO_RD:
                held.pop(rd, None)
            after_delay_slot = function == 0x09
        elif op == 3:
            after_delay_slot = True
        elif op in WRITES_RT or (op in (0x10, 0x11, 0x12) and rs in (0, 1, 2)):
            held.pop(rt, None)
        if returns:
            for register in CALLER_SAVED:
                held.pop(register, None)
    return found


def program_references(rom, starts):
    found = collections.defaultdict(list)
    for low, high in CODE:
        for address, uses in scan(rom[low:high], low + VRAM_BASE, starts).items():
            found[address].extend(uses)
    return found


def fields(word):
    """The opcode, rs, rt and signed immediate of an instruction."""
    return word >> 26, (word >> 21) & 31, (word >> 16) & 31, signed(word & 0xFFFF)


def copy_length(code):
    """The bytes a compiler's struct copy reads, or 0 when the code is not one.

    `code` starts at the addiu that takes the source address. The copy sets an end pointer N bytes on, loads four words
    a pass until the source reaches it, and may load the words left over.
    """
    words = [fields(word) for (word,) in struct.iter_unpack(">I", code[:len(code) // 4 * 4])]
    if not words or words[0][0] != ADDIU:
        return 0
    source = words[0][2]
    ends = [(index, rt, low) for index, (op, rs, rt, low) in enumerate(words[1:12], 1)
            if op == ADDIU and rs == source and rt != source and low > 0 and low % 16 == 0]
    if not ends:
        return 0
    first, end, length = ends[0]
    branch = next((index for index in range(first + 1, min(first + 24, len(words) - 1))
                   if words[index][0] == BNE and {words[index][1], words[index][2]} == {source, end}), None)
    if branch is None:
        return 0
    body = words[first + 1:branch + 2]
    loads = sorted(low for op, rs, _, low in body if op == LW and rs == source)
    steps = [low for op, rs, rt, low in body if op == ADDIU and rs == source and rt == source]
    if loads != [0, 4, 8, 12] or steps != [16]:
        return 0
    left = 0
    for op, rs, rt, low in words[branch + 2:branch + 10]:
        if op == LW and rs == source and low == left:
            left += 4
        # A jump, a branch or a write of the source register ends the copy.
        if op in (0x02, 0x03, 0x04, BNE) or (op in (ADDIU, LW, 0x0F) and rt == source):
            break
    return length + left


def check(layouts, sizes, references, rom):
    """Refuse a layout whose evidence names an instruction that does not reach it, or a width another one breaks."""
    at = collections.defaultdict(list)
    for address, uses in references.items():
        for pc, mnemonic in uses:
            at[pc].append((address, mnemonic))
    for layout in layouts:
        size = sizes[f"data_{layout.vram:08X}"]
        inside = range(layout.vram, layout.vram + size)
        match = ACCESS_EVIDENCE.match(layout.evidence)
        if match:
            mnemonic, pc = match[1], int(match[2], 16)
            if not any(address in inside and found == mnemonic for address, found in at.get(pc, [])):
                raise ValueError(f"{layout.vram:08X}: no {mnemonic} at {pc:08X} reaches it")
            widths = {WIDTHS[found] for address in inside for _, found in references.get(address, ())
                      if found in WIDTHS}
            if widths - {size // layout.count}:
                raise ValueError(f"{layout.vram:08X}: it is also accessed with the widths {sorted(widths)}")
        match = ADDRESS_EVIDENCE.match(layout.evidence)
        if match:
            pc = int(match[1], 16)
            if not any(address == layout.vram for address, _ in at.get(pc, [])):
                raise ValueError(f"{layout.vram:08X}: {pc:08X} does not reach its address")
        match = POINTER_EVIDENCE.match(layout.evidence)
        if match and struct.unpack_from(">I", rom, int(match[1], 16) - VRAM_BASE)[0] != layout.vram:
            raise ValueError(f"{layout.vram:08X}: the word at {match[1]} does not name it")
        if UNREAD_EVIDENCE.match(layout.evidence):
            reader = next((references[address][0][0] for address in inside if references.get(address)), None)
            if reader is not None:
                raise ValueError(f"{layout.vram:08X}: the row says it has no reader, {reader:08X} reaches it")
        match = COPY_EVIDENCE.match(layout.evidence)
        if match:
            offset = int(match[1], 16) - VRAM_BASE
            copied = copy_length(rom[offset:offset + 0x80])
            if not copied == int(match[2]) == size:
                raise ValueError(f"{layout.vram:08X}: {match[1]} copies {copied} bytes, the row states {size}")
