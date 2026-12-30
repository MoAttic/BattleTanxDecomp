"""Unit tests for tools/tree_check.py. Every file and message is made in memory."""

from __future__ import annotations

import importlib.util
import inspect
import unittest
from pathlib import Path

from cakeunbake.codecs import rnc
from cakeunbake_n64 import vadpcm

ROOT = Path(__file__).resolve().parent.parent
SPEC = importlib.util.spec_from_file_location("tree_check", ROOT / "tools" / "tree_check.py")
tree_check = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(tree_check)
HELD = tree_check.framework_runs()


def found(name: str, raw: bytes) -> list[str]:
    return [finding.split(": ")[1] for finding in tree_check.file_findings(name, raw, HELD)]


class FileTest(unittest.TestCase):
    def test_a_copy_of_a_framework_module_is_refused(self) -> None:
        for module in (rnc, vadpcm):
            with self.subTest(module.__name__):
                self.assertEqual(found("tools/x.py", inspect.getsource(module).encode()), ["copy"])

    def test_a_copy_with_other_comments_and_spacing_is_refused(self) -> None:
        source = inspect.getsource(vadpcm).replace("\n", "  # changed\n")
        self.assertEqual(found("tools/x.py", source.encode()), ["copy"])

    def test_every_tool_of_this_repository_is_its_own(self) -> None:
        for path in sorted([*(ROOT / "tools").glob("*.py"), *(ROOT / "ci").glob("*.py")]):
            with self.subTest(path.name):
                self.assertEqual(found(path.name, path.read_bytes()), [])

    def test_a_gpl_notice_is_refused(self) -> None:
        for line in ("under the GNU General " + "Public License", "SPDX-License-Identifier: " + "GPL-3.0-or-later"):
            with self.subTest(line):
                self.assertEqual(found("tools/x.sh", line.encode()), ["license"])

    def test_the_license_is_cc0(self) -> None:
        self.assertEqual(found("LICENSE", b"CC0 1.0 Universal"), [])
        self.assertEqual(found("LICENSE", b"MIT License"), ["license"])

    def test_extracts_and_binary_files_are_refused(self) -> None:
        self.assertEqual(found("a.rnc", b"text"), ["extract"])
        self.assertEqual(found("a.dat", b"a\x00b"), ["extract"])
        self.assertEqual(found("a.dat", b"\xff\xfe"), ["extract"])

    def test_an_assistant_name_is_refused(self) -> None:
        self.assertEqual(found("a.md", b"by Co" + b"pilot"), ["vendor"])


class CommitTest(unittest.TestCase):
    def test_one_line_of_the_form_passes(self) -> None:
        for message in ("fix(tools): cut the range\n", "feat(tools)!: drop the old form"):
            self.assertIsNone(tree_check.commit_finding("a" * 40, message))

    def test_a_body_a_long_line_and_another_form_are_refused(self) -> None:
        for message in ("fix(a): b\n\nbody", "fix(a): " + "b" * 100, "cut the range", ""):
            with self.subTest(message):
                self.assertIsNotNone(tree_check.commit_finding("a" * 40, message))


if __name__ == "__main__":
    unittest.main()
