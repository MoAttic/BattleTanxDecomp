"""Exercise the program data layouts with a synthetic dump, without a cartridge or a toolchain."""
import struct
import tempfile
import unittest
from pathlib import Path

from data_match import VRAM_BASE, Layout, Renderer, merge, number, read_layouts, records, shape, verify
from data_refs import check, copy_length, scan

BASE = VRAM_BASE + 0x100
HEADER = "typedef struct {\n    u8 type; /* mode */\n    u32 regs[2];\n} Mode;\nstruct Info { u16 width, height; };\n"


def renderer(data):
    with tempfile.TemporaryDirectory() as folder:
        header = Path(folder) / "records.h"
        header.write_text(HEADER)
        return Renderer(bytes(0x100) + data, records([header]))


class Numbers(unittest.TestCase):
    def test_floats_and_integers_read_back(self):
        self.assertEqual(number(struct.pack(">f", 1.0), "f32"), "1.0f")
        self.assertEqual(number(struct.pack(">f", 0.1), "f32"), "0.1f")
        self.assertEqual(number(struct.pack(">i", -2147483648), "s32"), "(-2147483647 - 1)")
        self.assertEqual(number(b"\xff\xff", "s16"), "-1")
        self.assertEqual(number(bytes(range(1, 9)), "u64"), "0x102030405060708ULL")

    def test_a_value_without_a_spelling_is_refused(self):
        with self.assertRaises(ValueError):
            number(b"\x7f\xc0\x00\x01", "f32")


class Definitions(unittest.TestCase):
    def test_record_fields_keep_their_padding(self):
        data = b"\x05\0\0\0" + struct.pack(">II", 1, 2)
        made = renderer(data)
        self.assertEqual(shape("Mode", made.structs), (12, 4))
        self.assertEqual(made.definition(Layout(BASE, "Mode", 1, "x")),
                         (f"Mode data_{BASE:08X}[1] = {{ {{ 0x5, {{ 0x1U, 0x2U }} }} }};\n", 12))

    def test_a_tagged_record_is_named_by_its_struct(self):
        made = renderer(struct.pack(">HH", 64, 32))
        self.assertEqual(shape("Info", made.structs), (4, 2))
        self.assertEqual(made.definition(Layout(BASE, "Info", 1, "x")),
                         (f"struct Info data_{BASE:08X}[1] = {{ {{ 0x40, 0x20 }} }};\n", 4))

    def test_pointers_name_their_targets(self):
        made = renderer(struct.pack(">II", 0x80000010, 0))
        text, size = made.definition(Layout(BASE, "p", 2, "x"))
        self.assertEqual((made.refs, size), ({0x80000010}, 8))
        self.assertIn("{ (void *)ref_80000010, 0 }", text)
        with self.assertRaises(ValueError):
            renderer(struct.pack(">I", 7)).definition(Layout(BASE, "p", 1, "x"))

    def test_strings_and_images(self):
        made = renderer(b'a"\n\0' + bytes(range(8)))
        self.assertEqual(made.definition(Layout(BASE, "str", 1, "x")), (f'char data_{BASE:08X}[] = "a\\"\\n";\n', 4))
        text, size = made.definition(Layout(BASE + 4, "i4:4x2", 1, "x"))
        self.assertEqual(size, 4)
        self.assertIn("[2][2] = { { 0x0, 0x1 }, { 0x2, 0x3 } }", text)
        text, size = made.definition(Layout(BASE + 4, "rgba16:2x2", 1, "x"))
        self.assertEqual(size, 8)
        self.assertIn("u16 data_80070104[2][2] = { { 0x1, 0x203 }, { 0x405, 0x607 } }", text)
        with self.assertRaises(ValueError):
            renderer(b"\x01\0").definition(Layout(BASE, "str", 1, "x"))
        self.assertEqual(renderer(b"a\r\n\0").definition(Layout(BASE, "str", 1, "x")),
                         (f'char data_{BASE:08X}[] = "a\\r\\n";\n', 4))

    def test_function_pointer_fields_are_pointers(self):
        made = renderer(bytes(8))
        made.structs["Step"] = ("Step", "s32 (*handler)(void *effect, s32 a); s32 a;")
        self.assertEqual(shape("Step", made.structs), (8, 4))
        self.assertEqual(made.value("Step", 0x100), "{ 0, 0 }")

    def test_an_unknown_type_is_refused(self):
        with self.assertRaises(ValueError):
            renderer(bytes(4)).definition(Layout(BASE, "word", 1, "x"))


class Verification(unittest.TestCase):
    layout = Layout(BASE, "u32", 1, "x")
    rom = bytes(0x100) + b"\1\2\3\4"

    def test_bytes_must_equal_the_dump(self):
        name = f"data_{BASE:08X}"
        verify([self.layout], {name: 4}, {name: 0}, b"\1\2\3\4", self.rom)
        with self.assertRaises(ValueError):
            verify([self.layout], {name: 4}, {name: 0}, b"\1\2\3\5", self.rom)
        with self.assertRaises(ValueError):
            verify([self.layout], {name: 4}, {name: 0, "data_next": 2}, b"\1\2\3\4", self.rom)

    def test_ranges_join_and_never_overlap(self):
        self.assertEqual(merge([[8, 12], [0, 4], [4, 8]]), [[0, 12]])
        with self.assertRaises(ValueError):
            merge([[0, 8], [4, 12]])


def code(*words):
    return scan(struct.pack(f">{len(words)}I", *words), 0x1000, {0x1000})


# lui v0,0x8014; lw v1,-64(v0); lw v0,0(a0); lw v1,-32(v0)
OVERWRITTEN = (0x3C028014, 0x8C43FFC0, 0x8C820000, 0x8C43FFE0)


class References(unittest.TestCase):
    def test_a_register_keeps_a_high_half_only_until_it_is_written(self):
        self.assertEqual(dict(code(*OVERWRITTEN)), {0x8013FFC0: [(0x1004, "lw")]})

    def test_an_indexed_access_reports_its_base_and_a_call_drops_it(self):
        # lui v0,0x8013; addiu v0,v0,0x10; addu v0,v0,a0; sw zero,4(v0); jal; nop; lw v1,0(v0)
        found = code(0x3C028013, 0x24420010, 0x00441021, 0xAC400004, 0x0C000000, 0, 0x8C430000)
        self.assertEqual(dict(found), {0x80130010: [(0x1004, "addiu")], 0x80130014: [(0x100C, "sw")]})

    def test_evidence_must_name_an_instruction_that_reaches_the_row(self):
        found = code(*OVERWRITTEN)
        row = Layout(0x8013FFC0, "s32", 1, "every access (lw at 00001004) has this width")
        check([row], {"data_8013FFC0": 4}, found, b"")
        for bad in (Layout(0x8013FFE0, "s32", 1, "every access (lw at 0000100C) has this width"),
                    Layout(0x8013FFC0, "u16", 2, "every access (lw at 00001004) has this width"),
                    Layout(0x8013FFC0, "p", 1, "code at 0000100C takes its address")):
            with self.assertRaises(ValueError):
                check([bad], {f"data_{bad.vram:08X}": 4}, found, b"")


    def test_a_pointer_row_needs_a_word_that_holds_its_address(self):
        rom = bytes(0x100) + struct.pack(">II", 0x80074000, 0x80074004)
        row = Layout(0x80074000, "str", 1, f"the pointer at {BASE:08X} names it, printable and terminated")
        check([row], {"data_80074000": 4}, {}, rom)
        with self.assertRaises(ValueError):
            check([Layout(0x80074004, "str", 1, row.evidence)], {"data_80074004": 4}, {}, rom)

    def test_a_row_without_a_reader_is_refused_when_one_reaches_it(self):
        found = code(*OVERWRITTEN)
        evidence = "no reader is known, a whole picture"
        check([Layout(0x8013FFC4, "u32", 1, evidence)], {"data_8013FFC4": 4}, found, b"")
        with self.assertRaises(ValueError):
            check([Layout(0x8013FFBC, "u32", 2, evidence)], {"data_8013FFBC": 8}, found, b"")


# addiu a2,a2,0x1AA0; addiu t0,a2,32; loop: lw v0..a1,0..12(a2); addiu a2,a2,16; bne a2,t0; nop; lw v0,0(a2); jr ra
COPY = (0x24C61AA0, 0x24C80020, 0x8CC20000, 0x8CC30004, 0x8CC40008, 0x8CC5000C, 0x24C60010, 0x14C8FFFA, 0,
        0x8CC20000, 0x03E00008)


class Copies(unittest.TestCase):
    def test_a_struct_copy_reads_its_loop_and_the_words_left_over(self):
        self.assertEqual(copy_length(struct.pack(f">{len(COPY)}I", *COPY)), 36)

    def test_other_code_is_not_a_copy(self):
        for words in (COPY[1:], COPY[:2], (*COPY[:3], 0, *COPY[4:])):
            self.assertEqual(copy_length(struct.pack(f">{len(words)}I", *words)), 0)

    def test_a_copy_row_states_exactly_the_bytes_copied(self):
        rom = bytes(0x100) + struct.pack(f">{len(COPY)}I", *COPY)
        found = {0x80071AA0: [(BASE, "addiu")]}
        row = Layout(0x80071AA0, "u32", 9, f"code at {BASE:08X} takes its address and copies these 36 bytes")
        check([row], {"data_80071AA0": 36}, found, rom)
        with self.assertRaises(ValueError):
            check([row], {"data_80071AA0": 32}, found, rom)


class Layouts(unittest.TestCase):
    def read(self, text):
        with tempfile.TemporaryDirectory() as folder:
            path = Path(folder) / "layouts.tsv"
            path.write_text(text)
            return read_layouts(path)

    def test_rows_need_evidence_and_the_columns(self):
        head = "vram\ttype\tcount\tevidence\n"
        self.assertEqual(self.read(head + "80125550\ts32\t1\tlw\n"), [Layout(0x80125550, "s32", 1, "lw")])
        with self.assertRaises(ValueError):
            self.read(head + "80125550\ts32\t1\t\n")
        with self.assertRaises(ValueError):
            self.read("vram\ttype\n")
