#!/usr/bin/env python3
"""Check what the tracked files and the commits may hold, next to the rules of `cakeunbake check`.

This repository is dedicated to the public domain under CC0, and the framework it uses is under the GPL. The tools
import the framework and never hold a copy of it.

- license: `LICENSE` is CC0 1.0. No other file carries a GPL notice.
- copy: no Python file shares `SHARED` runs of `RUN` code lines with a module of the installed framework.
- extract: no packed block of the dump is tracked, and every tracked file is UTF-8 text.
- vendor: no tracked file names an assistant product.
- commit: with --commits, every commit of the range has one `type(scope): subject` line of at most 100 characters.
"""

from __future__ import annotations

import argparse
import importlib.util
import re
import subprocess
import sys
from collections.abc import Iterable, Iterator
from pathlib import Path

RUN, SHARED = 5, 3
NOTICE = re.compile(r"GNU (?:Lesser |Affero )?General P[u]blic|SPDX-License-Identifier:\s*[AL]?G[P]L", re.I)
VENDOR = re.compile(r"\b(?:chat[g]pt|open[a]i|copil[o]t|cl[a]ude)\b", re.I)
SUBJECT = re.compile(r"[a-z]+\([^\s()]+\)!?: \S.*")
SUBJECT_LIMIT = 100
NO_COMMIT = "0" * 40

Run = tuple[str, ...]

FRAMEWORK = ("cakeunbake", "cakeunbake_n64", "cakeunbake_c", "cakeunbake_asm")

def code_lines(text: str) -> list[str]:
    """The lines that say something: no comment, no import and no line of three characters or less."""
    lines = (" ".join(line.partition("#")[0].split()) for line in text.splitlines())
    return [line for line in lines if len(line) > 3 and not line.startswith(("import ", "from "))]


def runs(text: str) -> set[Run]:
    lines = code_lines(text)
    return {tuple(lines[at : at + RUN]) for at in range(len(lines) - RUN + 1)}


def framework_runs() -> dict[Run, str]:
    """Every run of code lines in the installed framework and the module that holds it."""
    held: dict[Run, str] = {}
    for package in FRAMEWORK:
        spec = importlib.util.find_spec(package)
        if spec is None or not spec.submodule_search_locations:
            raise ModuleNotFoundError(f"{package} is not importable, run bin/dev-setup")
        home = Path(next(iter(spec.submodule_search_locations)))
        for path in sorted(home.rglob("*.py")):
            for run in runs(path.read_text(encoding="utf-8")):
                held.setdefault(run, path.relative_to(home.parent).as_posix())
    return held


def file_findings(name: str, raw: bytes, held: dict[Run, str]) -> Iterator[str]:
    """What is wrong with one tracked file. `held` is the result of `framework_runs`."""
    if name.endswith(".rnc"):
        yield f"{name}: extract: a packed block of the dump is never tracked"
    try:
        text = raw.decode("utf-8")
    except UnicodeDecodeError:
        text = "\0"
    if "\0" in text:
        yield f"{name}: extract: the file is not text"
        return
    if name == "LICENSE":
        if "CC0 1.0 Universal" not in text:
            yield f"{name}: license: the text is not CC0 1.0"
        return
    for number, line in enumerate(text.splitlines(), 1):
        if NOTICE.search(line):
            yield f"{name}:{number}: license: a GPL notice stands in a CC0 file"
        if VENDOR.search(line):
            yield f"{name}:{number}: vendor: the name of an assistant product"
    if name.endswith(".py"):
        shared = [held[run] for run in runs(text) if run in held]
        if len(shared) >= SHARED:
            source = max(sorted(set(shared)), key=shared.count)
            yield f"{name}: copy: {len(shared)} runs of {RUN} lines stand in {source} of the framework, import it"


def commit_finding(commit: str, message: str) -> str | None:
    """What is wrong with one commit message."""
    lines = [line for line in message.splitlines() if line.strip()]
    if len(lines) != 1:
        return f"{commit[:12]}: commit: the message has {len(lines)} lines, one is allowed"
    if len(lines[0]) > SUBJECT_LIMIT or not SUBJECT.fullmatch(lines[0]):
        return f"{commit[:12]}: commit: {lines[0]!r} is not `type(scope): subject` in {SUBJECT_LIMIT} characters"
    return None


def git(root: Path, *args: str) -> str:
    done = subprocess.run(["git", "-C", str(root), *args], capture_output=True, check=True)
    return done.stdout.decode("utf-8")


def commits(root: Path, start: str, end: str) -> Iterable[str]:
    """The commits after `start` up to `end`, merges left out. `end` alone when `start` is not known here."""
    known = start and start != NO_COMMIT
    if known:
        probe = subprocess.run(["git", "-C", str(root), "cat-file", "-e", f"{start}^{{commit}}"], capture_output=True)
        known = probe.returncode == 0
    span = [f"{start}..{end}"] if known else ["-n", "1", end]
    return git(root, "rev-list", "--no-merges", *span).split()


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description="Check the license, the text and the commits of the tree")
    parser.add_argument("--root", type=Path, default=Path("."))
    parser.add_argument("--commits", nargs=2, metavar=("START", "END"), help="check these commit messages instead")
    args = parser.parse_args(argv)
    if args.commits:
        messages = ((c, git(args.root, "show", "-s", "--format=%B", c)) for c in commits(args.root, *args.commits))
        findings = [finding for c, message in messages if (finding := commit_finding(c, message))]
    else:
        try:
            held = framework_runs()
        except ModuleNotFoundError as error:
            print(f"tree_check: {error}", file=sys.stderr)
            return 1
        names = [name for name in git(args.root, "ls-files", "-z", "--cached").split("\0") if name]
        present = [name for name in names if (args.root / name).is_file()]
        findings = [f for name in present for f in file_findings(name, (args.root / name).read_bytes(), held)]
        if "LICENSE" not in present:
            findings.append("LICENSE: license: the file is missing")
    for finding in findings:
        print(f"tree_check: {finding}", file=sys.stderr)
    print(f"tree_check: {len(findings)} findings")
    return 1 if findings else 0


if __name__ == "__main__":
    raise SystemExit(main())
