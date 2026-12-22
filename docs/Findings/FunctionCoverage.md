<!-- cakeunbake:nav:begin -->
[Prev](CodingScheme.md) | [Up](../Home.md) | Next
<!-- cakeunbake:nav:end -->

# Function Coverage

CakeUnbakeFramework `148cbdb98222` read the US dump with the N64 plugin.
The dig found 1,063 strings, 22 rows of hints and no confirmed source files.
The reconstructed names follow [CodingScheme](CodingScheme).
All 16 steps of `recipes/main.toml` report applied.

## Evidence

- The cache loops at `800771BC` and `800771D8` walk 16 byte data lines and 32 byte instruction lines.
- The PI read at `80077930` waits for a completion message.
- The next two routines start thread 1 and run its idle loop after setting up the PI manager.
- Both routines share the cartridge startup unit `cart_boot.c`.
- Both camera setters store a field before calling the same camera update.
- Callers pass the player camera, an anchor and a mode.
- The player lookup scales the index by the record size of 840 bytes.
- The navigation routines use the second half of a corner and average both coordinates of two points.
- They index the enabled flags through the kind table.
- The checksum sums bytes 4 through 255 of a page.
- The angle routine complements a distance over half a turn.
- The rail score uses position divided by length and reverses it according to the player flag.

## Counts

The earlier readme at `231b9a8b489b` reported 842 exact, 20 fuzzy and 874 remaining.
The current report uses the source forms in `Artifacts/MODULES.tsv` and the linked symbols.
The counts below use that definition throughout.

- The starting ledger had 819 C bodies and 17 SDK assembly functions. It marked 18 drafts.
- The guarded `__osPiRelAccess` was listed as assembly. Counted as a draft it gives 836 exact, 19 fuzzy and 881 remaining.
- The guarded alternative to SDK `bcopy` occupies the same boundary as the exact SDK implementation and earns no second credit.
- The wave adds 103 C bodies in 62 units. Of these, 38 passed the matching link and 65 remain guarded.
- The report counts 874 exact, 84 fuzzy and 778 remaining.
- That gives 958 of 1,736 boundaries with source, or 55.18%.
- The 22 fragments remain in the ledger and outside the denominator.
- The US image matched all 8,388,608 bytes and SHA-1 `535860d941738ac1210c20a9b80114fea0e0ff17`.
- This verifies the matching link. Guarded alternatives compile separately.
- Their scores measure MIPS instruction similarity after relocation. They do not prove runtime behavior.
- The N64 code region spans ROM offsets `6000` to `B5550`, including gaps.
- The report awards no separate data credit, because the mixed compiler link does not establish data object provenance.
- Its byte percentages therefore differ from the legacy progress chart.

## Guardrails

The first lint run found 826 errors in 688 files. The wave ends with 879 in 693 files.
The difference includes 65 added draft guards. Findings outside those guards fell from 806 to 794.

- Placeholder occurrences went from 3,681 to 3,658 for `func_`.
- They went from 4,535 to 4,595 for `D_`, from 2,115 to 2,074 for `INCLUDE_ASM` and from 336 to 341 for `unk`.
- The budgets record the ending counts.
- The phase report lists 1,587 placeholder names in the function map, counting each entry once.
- Missing header ownership fell from 11 to 6. Source externs fell from 36 to 33.
- The remaining ownership findings concern SDK functions.
- The two integer pointer findings, one pointer offset and one fake match finding are gone.
- Four inline assembly findings remain in the existing assembly include machinery.
- The run holds eight macro findings, 85 guarded alternatives and 743 naming findings.
- The full lint command exits with 1.

<!-- cakeunbake:related:begin -->
---

## Related

- Uses: none
- Used By: none
- Related Blobs: none
<!-- cakeunbake:related:end -->
