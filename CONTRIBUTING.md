# Contributing to BattleTanx

## Build

You need GNU Make, curl, tar, sha256sum, Python 3.12 or later, cpp, the MIPS binutils (`mips-linux-gnu-as`, `-ld`, `-objcopy`)
and splat:

```sh
python3 -m pip install -r requirements.txt
```

Put your own big-endian cartridge dumps at these paths:

- `roms/baserom.us.z64`

```sh
make
```

`make` (the same as `make check`) splits each dump into `asm/<version>/` with splat the first time (`make extract`
does it again), then builds every version and verifies each ROM's SHA-1. The compilers and n64link are downloaded
into `tools/` and checked against their pinned SHA-256 hashes. Tool commands default to conventional names; put
other paths in `local.mk`.

## CakeUnbake

The matching Makefile needs no CakeUnbakeFramework helper. Its local passes are
`ci/fill_data.py` and `ci/trim_text.py`, plus `ci/trim_rodata.py`.

Make downloads the AbuMasN64 v0.5.0 release asset into `tools/abumas` and checks
its SHA-256 hashes, so no `local.mk` override is needed. To use another build,
set `ABUMAS` in `local.mk`.

Run the adapter from the repository root.

```sh
python3 -IB -m unittest discover -s ci
python3 -I ci/cake.py
```

The adapter runs the mixed compiler link and calls `cakeunbake verify`
and `cakeunbake dig`. It compiles the guarded objects, checks the ledger
against linked addresses and writes the US maps. It runs `cakeunbake recipe
status`, `cakeunbake report`, `cakeunbake phase` and `cakeunbake lint`.
The final exit status preserves lint failures. See the
[baseline and counting rules](docs/Findings/FunctionCoverage.md).

## License

Every file here is CC0. Import CakeUnbakeFramework, which is under the GPL, and never copy its code into a file.
`tools/tree_check.py` compares each Python file with the framework.

## Pull requests

Run `make` before opening a pull request; every version must still match.
