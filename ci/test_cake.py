"""Exercise report classification without a cartridge or toolchain."""
import unittest
from unittest.mock import patch

from cake import c_data_ranges, classify, move_c_functions, promote


class DataAccounting(unittest.TestCase):
    def test_only_compiled_sections_inside_the_segment_count(self):
        link_map = "\n".join([
            " .data          0x00000010       0x40 src/ignored_before_the_map.c.o",
            "Linker script and memory map",
            " .data          0x00000100       0x20 src/a.c.o",
            " .data.D_1      0x00000120       0x20 src/a.c.o",
            " .rodata        0x00000140       0x40 src/b.c.o",
            " .data          0x00000180       0x10 src/c.s.o",
        ])
        self.assertEqual(c_data_ranges(link_map, [(0x110, 0x160)]), [[0x110, 0x120], [0x140, 0x160]])
        self.assertEqual(c_data_ranges(link_map, [(0x170, 0x190), (0x100, 0x110)]), [[0x100, 0x110], [0x170, 0x180]])

    def test_a_map_without_a_memory_map_is_refused(self):
        with self.assertRaises(ValueError):
            c_data_ranges("", [(0, 1)])


class SourceClassification(unittest.TestCase):
    row = {"symbol": "readPage", "vram": "0x1000", "body": "C"}
    addresses = {"readPage": 0x1000}
    include = 'INCLUDE_ASM("main", readPage);'
    source = "int readPage(void) { return 1; }"

    @patch("cake.Path.read_text", return_value="OBJS_us := build/us/a.c.o build/us/b.c.o build/us/split.c.o")
    @patch("cake.defined_functions", return_value={"readPage"})
    def test_promote_only_named_drafts(self, defined, read_objects):
        rows = [
            dict(self.row, body="draft", module="a.c"),
            dict(self.row, symbol="other", body="draft", module="b.c"),
        ]
        with self.assertRaises(ValueError):
            promote(rows, ["other"])
        with self.assertRaises(ValueError):
            promote(rows, ["readPage", "unknown"])
        with self.assertRaises(ValueError):
            promote(rows, ["readPage=missing.c"])
        self.assertEqual(rows[0]["body"], "draft")
        promote(rows, ["readPage=split.c"])
        defined.assert_called_with("split.c")
        self.assertEqual(rows[0], dict(self.row, module="split.c"))
        self.assertEqual(rows[1]["body"], "draft")
        with self.assertRaises(ValueError):
            promote(rows, ["readPage"])

    @patch("cake.Path.read_text", return_value="OBJS_us := build/us/split.c.o")
    @patch("cake.defined_functions", return_value={"readPage", "other"})
    def test_split_preserves_credit(self, defined, read_objects):
        rows = [dict(self.row, module="a.c"), dict(self.row, symbol="other", body="draft", module="a.c")]
        for bad in ["other=split.c", "readPage=missing.c", "readPage=split.c"]:
            with self.assertRaises(ValueError):
                move_c_functions(rows, ["readPage=split.c", bad])
            self.assertEqual(rows[0]["module"], "a.c")
        move_c_functions(rows, ["readPage=split.c"])
        self.assertEqual(rows[0], dict(self.row, module="split.c"))
        self.assertEqual(rows[1]["body"], "draft")

    def test_assembly_cannot_earn_exact_credit(self):
        with self.assertRaises(ValueError):
            classify(self.row, self.include, self.addresses, {})

    def test_wrong_link_address(self):
        with self.assertRaises(ValueError):
            classify(self.row, self.source, {"readPage": 0x2000}, {})

    def test_guarded_source_stays_fuzzy(self):
        row = dict(self.row, body="draft")
        text = f"#ifdef NON_MATCHING\n{self.source}\n#else\n{self.include}\n#endif"
        self.assertEqual(classify(row, text, self.addresses, {"readPage": 0.999}), ("fuzzy", 0.999))

    def test_source_forms(self):
        self.assertEqual(classify(self.row, self.source, self.addresses, {}), ("exact", 1))
        row = dict(self.row, body="asm")
        self.assertEqual(classify(row, self.include, self.addresses, {}), ("unmatched", 0))
