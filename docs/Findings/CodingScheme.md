<!-- cakeunbake:nav:begin -->
[Prev](CartridgeEvidence.md) | [Up](../Home.md) | [Next](FunctionCoverage.md)
<!-- cakeunbake:nav:end -->

# Coding Scheme

The US image preserves a project directory hint and diagnostic vocabulary.
It supplies no reliable original C filenames or identifier spellings.
The conventions below are reconstruction choices of this repository.
SDK spellings follow the evidence ledger in `versions/us/libultra_names.tsv`.

## Names and modules

- Filenames use lower snake case. Functions use lower camel case with a subsystem prefix.
- Record types use upper camel case. Constants use uppercase names.
- Unresolved symbols keep the `func_XXXXXXXX` and `D_XXXXXXXX` forms.
- A rename changes the callers, the declarations and the symbol facts together.
- `cart_transfer.c` owns the transfer routines from `80076000` to the start of `800768E4`.
- Two busy bits in the PI status guard word access. Byte extraction uses big endian lane order.
- The transfer dispatcher chooses aligned stores, byte copies or fills from range flags.
- The paired status helpers at `800771F4` and `80077200` read and write CP0 register 12.
- The mixed modules holding `debugHandleScreenshot` and `debugDumpTeamSettings` keep their address names.
- Their roles are not yet identified. The references are in [CartridgeEvidence](CartridgeEvidence).

## Module ledger

`Artifacts/MODULES.tsv` indexes the current source ownership. The `rom` and `vram` columns hold start addresses.
The decimal byte count is the mapped span including any alignment.

- `C` marks a normal C body.
- `draft` marks a guarded C alternative.
- `sdk` marks a native SDK assembly source.
- `asm` marks an assembly include.
- `fragment` marks an include grouped with the previous entry by the progress tool.

SDK assembly takes precedence when the same symbol also has a draft.

## C and verification

- Code uses the existing ultra64 types and C89 declarations.
- Bit shifts use unsigned operands. Device registers use volatile access.
- Unaligned transfers use explicit byte order.
- A field name appears only when loads, stores and callers agree.
- Cross module calls use the shared declarations. Code preserves the O32 ABI.
- `config/build.toml` holds the compiler and file selection.
- The US build uses KMC GCC 2.7.2 by default, with SN64 GCC 2.8.1 and IDO 7.1 overrides.
- `requirements.txt` pins splat and spimdisasm.
- `make check` with a local dump compares the whole rebuilt ROM digest to the US digest.
- A draft sits behind `#ifdef NON_MATCHING` with its original assembly include in the other branch.
- Drafts compile separately. Agreement is recorded only after comparison.
- A body is promoted after a successful exact link and cartridge check.
- Embedded bytes, instruction patches and artificial expressions are never used to raise a score.

<!-- cakeunbake:related:begin -->
---

## Related

- Uses: none
- Used By: [FunctionCoverage](FunctionCoverage.md)
- Related Blobs: none
<!-- cakeunbake:related:end -->
