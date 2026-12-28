# Run Like Hell (PS2) decompilation

A matching decompilation of *Run Like Hell* for the PlayStation 2 (USA,
`SLUS-20037`). The game's own code is decompiled into C and compiles, with the
original compiler and assembler, into an `SLUS_200.37` executable byte-identical
to the retail disc.

No game files are included. You need your own copy of the game.

This project was created alongside the companion native Rust/Bevy port
([`RLH-Rust-Bevy`](https://github.com/WozzySalmon/RLH-Rust-Bevy)) to provide
readable, verified C and structure layouts instead of raw Ghidra output. The
decompilation stays strictly separate from the port: C from this repository is
never copied into the port or its documentation.

| | |
|---|---|
| Version | USA, `SLUS-20037` |
| `SLUS_200.37` SHA-1 | `53bbd03defb58e8b95cb78954db8c02559c6da4b` |
| Developer / middleware | Digital Mayhem; RenderWare 3.2, libpng, zlib |
| Compiler / assembler | SN Systems EE GCC `2.9-ee-991111b/r4` (`-O2 -G8`, C and C++) and SN Systems `ps2eeas` 1.8.19.316 |

## Status

- **Byte-identical retail rebuild:** `scripts/build_game.py` builds
  `build/game/SLUS_200.37` from `src/` with a matching SHA-1 to the retail disc.
- **Game code (`src/`):** **2,692 of 2,695** functions match the original byte
  for byte (**99.8%** of decompiled code, 952,648 of 954,404 bytes):
  - **2,691** match in plain C (65 compiled as C++, marked with
    `#define BUILT_AS_CXX`).
  - **1** (`translucent_draw_section`) is a forced match using a `volatile`
    workaround ([`research/matching/volatile-ruling.md`](research/matching/volatile-ruling.md)).
  - **3** are written in plain C but remain 11 instructions off in total:
    `automap_material_whiten` (2), `bolt_spawn` (4), and `creature_chase_check`
    (5). Notes on what was tried live in [`research/matching/open/`](research/matching/open/).
  - Six additional entries in the symbol export have no separate file on
    purpose: five jump-table cases inside `src/npc_update.c` and the crt0
    assembly `entry` ([`research/status-notes.tsv`](research/status-notes.tsv)).
- **Out of scope (kept from the disc):** Sony's libraries, RenderWare, libc,
  libpng, zlib, VU microcode, and the game's data tables and variables stay as
  original bytes from your disc.
- **All-source test build (`--ours`):** `scripts/build_game.py --ours` also
  links our C for the 3 non-matching functions (11 instructions off the disc
  binary). It boots from power-on in PCSX2 and plays into the first level
  (`scripts/run_game.py`).

Full counts live in [`research/status.md`](research/status.md), and project
history and next steps live in [`HANDOFF.md`](HANDOFF.md).

## Repository layout

| Path | Contents |
|---|---|
| `src/` | Decompiled game functions, one function per file |
| `include/` | Shared structs, helpers, and global declarations (`rlh.h` defines `AT`, `AT_ABS`, and `OWN`) |
| `scripts/` | Build, verification, replay, and analysis scripts; unit tests in `scripts/tests/` |
| `research/` | Matching notes, compiler findings, and status reports ([index](research/README.md)) |

## Setup

### Requirements

- Linux, Python 3, `python3-numpy`, and `binutils-mips-linux-gnu`
- [`wibo`](https://github.com/decompals/wibo) (recommended, roughly 8x faster)
  or 32-bit Wine (`wine32:i386` on Debian) to run SN Systems' Windows binaries

### Compilers

Download the preserved PS2 toolchains from
[decomp.me's compiler archive](https://github.com/decompme/compilers) (release
`compilers`) and unpack them into `compilers/` (git-ignored):

| Archive | Unpack to | Role |
|---|---|---|
| `ee-gcc2.9-991111.tar.gz` | `compilers/ee-gcc2.9-991111b/` | SN Systems' EE GCC `2.9-ee-991111b/r4` (the game's compiler) |
| `ee-gcc2.9-991111.tar.xz` | `compilers/ee-gcc2.9-991111/` | Sony's Linux build (preprocessor and non-match assembler) |
| `ee-gcc2.95.2-273a.tar.gz` | `compilers/ee-gcc2.95.2-273a/` | Provides SN Systems' `ps2eeas` 1.8.19.316 (the game's assembler) |
| `ee-gcc2.96` | `compilers/ee-gcc2.96/` | Assembler used by `scripts/cc.sh` for alternate compilers |

Place `wibo` at `compilers/wibo` to use it automatically; otherwise the scripts
fall back to 32-bit Wine (`wineprefix32/`). See
[`research/matching/compiler.md`](research/matching/compiler.md) for details on
how the compiler and assembler were identified.

### Environment variables

- `RLH_DATA`: path to your extracted disc folder containing `SLUS_200.37` (or
  set `RLH_ELF` directly to the `SLUS_200.37` file).
- `RLH_PORT`: path to the companion port checkout if it is not at
  `../run_like_hell_bevy`. The build and check scripts read its Ghidra symbol
  export (`local-reference/ghidra-symbols.json`) and its Rust R5900 interpreter
  (`scripts/r5900/`, built automatically with `cargo` on first use; override
  with `RLH_R5900`).

## Building and checking

```sh
export RLH_DATA=/path/to/extracted/disc

scripts/build_game.py          # Build build/game/SLUS_200.37 and verify its SHA-1
scripts/build_game.py --ours   # Also link our C for the 3 non-matching functions
scripts/check.sh               # Run match checks, unit tests, full build, and status check (~30 s)
scripts/run_game.py            # Boot the built ELF in PCSX2 and walk into level 1 (~90 s)
```

To run only the Python unit tests:

```sh
RLH_DATA=/path/to/extracted/disc python3 -m unittest discover -s scripts/tests
```

## Scripts and tools

### Build and verification

| Script | Purpose |
|---|---|
| `check.sh` | Runs the full check suite: `match_check.py` on all of `src/`, unit tests, `build_game.py`, and a status check |
| `build_game.py [--ours] [--layout]` | Compiles `src/`, resolves symbols, inserts game code into the disc ELF, and verifies the SHA-1 (~5 s incremental, ~35 s clean). `--layout` regenerates `research/game-layout.tsv` when a file's strings or tables change |
| `build.sh SRC OBJ` | Compiles one file with Sony's `cpp`, SN's `cc1 -O2 -G8` (or `cc1plus` when `#define BUILT_AS_CXX` is set; override with `RLH_AS_C=1` or `RLH_CC=NAME`), and `as -G0`. Set `MATCH_BUILD=1` to assemble with `ps2eeas` |
| `match_check.py [--show] [-j N] SRC ...` | Compiles files in match mode, compares every instruction and resolved address/data reference against the original binary, and verifies normal-build linking |
| `status.py [--check] [--from FILE]` | Audits `src/` and writes `research/status.md`, `build/status.tsv`, and `build/progress.html` |
| `progress_map.py [STATUS_TSV] [-o OUT]` | Generates the offline interactive progress heatmap (`build/progress.html`) |
| `run_game.py [--elf FILE]` | Boots a built binary in PCSX2 from power-on, starts a new game, walks into the first level, and saves screenshots to `build/game/shots/` |

### Replay and behavioral testing

| Script | Purpose |
|---|---|
| `swap_check.py SRC ... [--state NAME] [--updates N] [--reaching]` | Splices compiled functions into the R5900 interpreter, replays savestates alongside the original binary, and diffs RAM after each update. Set `SWAP_DRAW=0` to skip the draw pass |
| `coverage_map.py [--updates N]` | Replays usable savestates with instruction and branch coverage, writing `research/coverage-map.md` and `.tsv` |
| `replay_trace.py STATE TRACE [N]` | Replays a level update in the interpreter and compares actor state against a PS2 trace |
| `replay_p2m2/` | Plays PCSX2 `.p2m2` input recordings headlessly via `LD_PRELOAD` and compares recorded traces (`compare_traces.py`) |
| `hwtest/` | Real-hardware PS2 float test comparing FPU and VU0 operations against the R5900 interpreter ([`scripts/hwtest/README.md`](scripts/hwtest/README.md)) |

### Disassembly and matching helpers

| Script | Purpose |
|---|---|
| `fn.py ADDR\|NAME` | Disassembles a function with resolved call/global names, tracked register values, and port citations |
| `cmp.py ELF OBJ SYMBOL ADDR --len N` | Compares a compiled function against the original with relocations masked (`--diff`, `--show`) |
| `adiff.py` | Prints side-by-side instruction diffs for a non-matching function |
| `callers.py ADDR` | Lists calls and data pointers to an address in the executable |
| `gpref.py ADDR` | Lists gp-relative loads and stores for a global |
| `field.py OFFSET [ops]` | Finds game-code instructions accessing a struct offset |
| `permuter/` | [`decomp-permuter`](https://github.com/simonlindholm/decomp-permuter) setup for this project ([`scripts/permuter/README.md`](scripts/permuter/README.md)) |
| `cc.sh COMPILER FLAGS SRC OBJ` | Runs any unpacked compiler from `compilers/` |
| `elf_fix.py OBJ` | Reorders old-assembler symbol tables so modern `ld` accepts the object |
| `disc.py` | Reads files and sectors directly from the PS2 disc image (`RLH_ISO` or `${RLH_DATA}.iso`) |
| `linkhash.py OUT [SRC ...]` | Hashes linked code with resolved addresses to confirm refactors leave output unchanged |
| `uncovered.py ALL.txt` | Reports game-code ranges not covered by `src/` |
| `port.py`, `paths.py` | Shared path helpers for the disc binary, companion port checkout, and R5900 interpreter |

## Credits & Thanks

This project relies on many open-source tools, preserved PS2 compiler archives,
and community resources. See [`CREDITS.md`](CREDITS.md) for the full list and
acknowledgments.

## License

This project's own work is dedicated to the public domain under CC0 1.0 (see
[`LICENSE`](LICENSE)). No copyrighted game assets or binaries are included.
