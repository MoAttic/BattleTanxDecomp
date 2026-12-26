"""Exercise the program data layouts with a synthetic dump, without a cartridge or a toolchain."""
import struct
import tempfile
import unittest
from pathlib import Path

from data_match import (VRAM_BASE, Layout, Renderer, counted, merge, number, read_layouts, records, shape, unread,
                        verify)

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
        with self.assertRaises(ValueError):
            renderer(b"\x01\0").definition(Layout(BASE, "str", 1, "x"))

    def test_function_pointer_fields_are_pointers(self):
        made = renderer(bytes(8))
        made.structs["Step"] = ("Step", "s32 (*handler)(void *effect, s32 a); s32 a;")
        self.assertEqual(shape("Step", made.structs), (8, 4))
        self.assertEqual(made.value("Step", 0x100), "{ 0, 0 }")

    def test_unread_fields_are_not_counted(self):
        structs = renderer(b"").structs
        structs["Inner"] = ("Inner", "u8 unread00[4]; u32 used;")
        structs["Outer"] = ("Outer", "u16 used; Inner inner[2];")
        self.assertEqual(unread("Outer", structs), [(4, 4), (12, 4)])
        self.assertEqual(counted(Layout(BASE, "Inner", 2, "x"), 16, structs),
                         [[BASE + 4, BASE + 8], [BASE + 12, BASE + 16]])
        self.assertEqual(counted(Layout(BASE, "u32", 2, "x"), 8, structs), [[BASE, BASE + 8]])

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
