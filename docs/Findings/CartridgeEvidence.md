<!-- cakeunbake:nav:begin -->
Prev | [Up](../Home.md) | [Next](CodingScheme.md)
<!-- cakeunbake:nav:end -->

# Cartridge Evidence

The scan covers all 8,388,608 bytes of the big endian US release `NBXE` with SHA-1 `535860d941738ac1210c20a9b80114fea0e0ff17`.
Offsets are hexadecimal ROM offsets. For the main span, add `0x80070000` to get the runtime address.

## Method

- The dump was wrapped in an ELF32 big endian MIPS data section at address zero with GNU objcopy.
- The CakeUnbake `readers.strings.Strings` reader ran on that section.
- Its address column gives the ROM offset. The file offset column includes the ELF header.
- The wrapper adds no original debug sections or symbol tables.
- The reader found 3,883 terminated runs of at least four printable characters, including tabs and line endings.
- It classified 3,813 as plain text, 60 as possible formats, five as versions, three as source filenames and two as assets.
- The scan found zero assert hits and zero source path hits.
- Unterminated runs were inspected, and diagnostics, SDK names and source extensions were searched.
- The scan cannot exclude strings inside compressed data.

## Strings

- At `1150` a Windows drive path under a directory named `bs64` points to a numbered raw screenshot.
- The address calculation at `C138` sits inside `debugHandleScreenshot`.
- The directory is a project hint. It does not establish a source tree or a coding style.
- The range `11DC` through `1340` is a report of level, campaign or multiplayer mode, team index and aggression.
- The report also lists intelligence, attack, defense, AI speed, firing rates, rail movement and per item tuning.
- The 17 address calculations from `C8DC` through `CC7C` in `debugDumpTeamSettings` include the mode labels and a trailing blank line.
- The numeric fields use integer and floating point conversions. The lines end in `CRLF`.
- The remaining readable formats at `13D0..1404`, `21F8`, `2DFC..2E08`, `3C80..3D9C` and `5428` concern scores, codes, time and waves.
- Test labels sit at `1644..165C` and `C543C..C54C8`. Controller and save errors sit at `38F0` and `39E8`. A cheat label sits at `4220`.
- These strings alone do not identify a debug function.
- The apparent header names at `2A5140`, `2A5BAA` and `2A7314` repeat one four character fragment outside the main span.
- The apparent version strings at `C30C4..C4184` use the word build in ordinary narrative.
- Neither group supports an original filename or a compiler version.
- The credit at `C4E8C` identifies 3DO.
- The graphics microcode banner at `D5550` identifies Nintendo F3DEX 1.21. It does not date every SDK object.
- The SDK ledger `versions/us/libultra_names.tsv` started with 119 rows.
- Those rows held two exact comparisons, 16 instruction bag comparisons, 49 call relationships and 52 semantic identifications.

## Boundary check

- Aligned direct JAL targets in the mapped spans were decoded and compared with the symbol starts.
- Two calls targeted `80111E14`, previously data. Exception and yield paths also jump there.
- The code pops the run queue, marks the selected thread running and restores context through the exception return at `80111F8C`.
- A separate exit stub at `80111F90` calls the thread destructor with a null argument.
- The thread constructor loads this address at `801115B0` and `801115D4`.
- These two SDK entries account for 396 bytes previously assigned to data.
- After the split, all 1,109 distinct direct targets resolve.
- Indirect calls, tail jumps and incidental instruction patterns are not yet reviewed.

## Function counts

- The original progress summary lists 830 of 1,736 functions.
- The checked in symbol table and map at the same revision each contain 1,756 function entries.
- `Artifacts/MODULES.tsv` keeps every entry and adds both SDK starts.
- CakeUnbake64 groups 22 of the 1,758 entries with the previous function when counting progress. That leaves 1,736 scored functions.
- The fragment heuristic looks for a missing normal return or an unmatched frame restore.
- Its 22 hits include 18 short anonymous spans, `cartInstallExceptionVector`, `send_mesg` and both newly identified SDK entries.
- The split raises mapped code without raising the function denominator.
- An exception return and a thread exit need no ordinary return to their caller.

## Reproduction

- The matching build used CakeUnbake64 helpers from revision `290bc0aa`, GNU MIPS binutils 2.44 and the compiler releases in the Makefile.
- The AbuMasN64 release asset for v0.5.0 was republished on 2026-12-13, so the Makefile digests of the earlier asset no longer matched.
- The Makefile pins the published archive (`ae0b8f04`) and its executable (`3753bff5`).
- The rebuilt cartridge matched the input byte for byte.
- The framework reported 842 exact functions, 20 fuzzy and 874 remaining.
- The 12 new exact C bodies account for 656 bytes.
- The module table describes source forms. The framework also counts handwritten assembly and partial credit.
- A zero similarity in the generated map can mean a local score was unavailable.

## Unmatched program data

The report has two data segments, 158,384 bytes together. `ci/data_match.py` and the linked C files place 155,676 of them.
The other 2,708 bytes are not counted and are not restated as raw bytes.

- `boot_data` is `0x80071040..0x80076000`, 20,416 bytes. 18,968 are placed and 1,448 are not.
  The `entry` code segment before it, `0x80071000..0x80071040`, is the boot stub the header entry point names.
  It is still included raw, so it counts as unmatched code.
- `data` is `0x80125550..0x80147040`, 137,968 bytes. 136,708 are placed and 1,260 are not.
- Two unused sky pictures are placed at `0x80139A48` and `0x8013D550`. Each is 128 by 59 RGBA16 texels, 15,104 bytes.
  An end of display list command sits right before each. They render as a dark and a bright dusk sky.
  No code reference, RAM address or uncached address of them is known, and their rows say so.
  `ci/data_match.py` refuses such a row when the reference scan finds an instruction that reaches it.
- Most open bytes are alignment holes. Many of them hold pieces of the document index described below.
- The rest are small values and one table of six named AI actions at `0x801359F0` with no reader found.
- An earlier scan kept a `lui` high half in a register after the register was overwritten.
  It gave 59 rows (367 bytes) inside the picture readers that do not exist. Those rows are removed,
  and `ci/data_match.py` now refuses a row whose cited instruction does not reach it.

## Leftovers of a development PC

The cartridge image was mastered over older data, which shows wherever the build wrote nothing.
`ci/blobs.py` decodes and encodes 7,507,520 of the 7,507,904 blob bytes exactly. The last 384 are alignment holes.

- `D7360..FEFFC` is a document search index of a PC. No game code reads it. `ci/blob_index.py` describes the format.
- It holds sorted words and numbers with the files that contain them, property values, file records and a page directory.
- The encoder works out the page headers, the runs over a page end and the fill. The result equals the dump.
- The product that wrote the index is not identified.
- `FEFFC..100000` is a copy of texture bytes that also sit at `6631CC`.
- `7E76D0..7E7C50` is a level map between two maps of the second image table. No row of the table names it.
- `2C19B0..2C3E50` is a set of four RGBA16 textures. No reader is known.

<!-- cakeunbake:related:begin -->
---

## Related

- Uses: none
- Used By: [CodingScheme](CodingScheme.md)
- Related Blobs: none
<!-- cakeunbake:related:end -->
