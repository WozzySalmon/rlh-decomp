# Run Like Hell: decomp

A decompilation of Run Like Hell, PS2 US release SLUS-20037, into C that
matches the original's game code byte for byte, but for three functions a few
instructions off (`research/status.md`). `scripts/build_game.py` builds the
whole game from it: the same file as the disc's `SLUS_200.37`. The libraries
and the game's variables and tables come from your own copy of the disc.

It exists to make the port easier: the native Rust/Bevy port in
`../run_like_hell_bevy` (github.com/WozzySalmon/RLH-Rust-Bevy) reads the
original's rules, and checked C with real structure layouts is easier to
read than Ghidra's output.

**Keep this code separate from the port.** Never copy C from this repository
into `../run_like_hell_bevy` or its docs.

## Layout

Where things stand: `HANDOFF.md`, and in numbers `research/status.md`.

| Path | What |
|---|---|
| `src/` | The game's functions, one per file, named after the function |
| `include/` | The shared structures and globals; how a global gets its address is in `rlh.h` (`AT`, `AT_ABS`, `OWN`) |
| `scripts/` | Build, checks and tools (below); their tests in `scripts/tests/` |
| `research/` | The notes (`research/README.md`) |

## Build and check

    export RLH_DATA=/path/to/the/extracted/disc
    scripts/build_game.py       # the whole game: build/game/SLUS_200.37, the disc's file
    scripts/check.sh            # every file, every test and the build, in about half a minute
    scripts/run_game.py         # boots it in PCSX2 and walks into the first level

## Setup

- The compilers come from decomp.me's public archive
  (`github.com/decompme/compilers`, release `compilers`): unpack each into
  `compilers/<name>/`. The one the game was built with is SN Systems' build
  of EE GCC 2.9-ee-991111 (its version string: `2.9-ee-991111b/r4`), found
  2026-12-24: unpack `ee-gcc2.9-991111.tar.gz` into
  `compilers/ee-gcc2.9-991111b/`. Sony's build, `ee-gcc2.9-991111.tar.xz`
  (into `compilers/ee-gcc2.9-991111/`), gives the preprocessor and the normal
  build's assembler; its compiler differs in a few details
  (`research/matching/compiler.md`). `ee-gcc2.96` supplies the assembler
  `cc.sh` uses for the others. SN's builds (`991111b`, the 2.95.x) are Windows
  programs: they run under `compilers/wibo` when it is there
  (`github.com/decompals/wibo`; the same output, about 8 times faster), else
  under Wine (`wineprefix32/`, 32-bit; Debian needs the `i386` architecture
  and `wine32:i386`). Neither folder is committed.
- `RLH_DATA`: the extracted disc's root (for `SLUS_200.37`), or `RLH_ELF`
  for the executable itself.
- `RLH_PORT`: the port's checkout, if it isn't `../run_like_hell_bevy`. Its
  `local-reference/ghidra-symbols.json` (from its
  `scripts/check_addresses.py --export`) names the functions and data.
  Its `scripts/r5900/` is the R5900 interpreter every check here runs on, built with cargo on first use
  into the port's `target/r5900/` (`scripts/port.py`).

## Scripts

`scripts/check.sh` runs the tests too; alone: `RLH_DATA=... python3 -m unittest discover -s scripts/tests`.
Debian's `binutils-mips-linux-gnu` and `python3-numpy` are needed.

| Script | What |
|---|---|
| `check.sh` | **Every check at once**, in about half a minute: `match_check.py` over all of `src/`, every test, the whole-game build, and `research/status.md` brought up to date |
| `build.sh SRC OBJ` | Compiles one file the way the game was built: Sony's 2.9-ee-991111 `cpp` (with `include/`), SN Systems' `cc1 -O2 -G8` of the same version (`RLH_CC=NAME`, environment: another of `compilers/`), `as -G0`; an assembler warning fails the build. `MATCH_BUILD=1` (environment): the match build, globals in the game's own form (`include/rlh.h`) and assembled by the game's own assembler, SN Systems' `ps2eeas` 1.8.19.316 (from `compilers/ee-gcc2.95.2-273a`; Windows, run under `wibo` or Wine). A file with the line `#define BUILT_AS_CXX` is compiled by the same release's C++ compiler (`include/rlh.h`); `RLH_AS_C=1`: as C all the same |
| `swap_check.py SRC [SRC ...] [--state NAME ...] [--updates N] [--reaching]` | **The check of decompiled functions**: links them past 32 MB, jumps the original to it, replays savestates (default: every one not held out and every playthrough snapshot, `RUN/NAME`, with the player's recorded input; 300 updates) beside an untouched replay and compares the RAM after each update; reports the first difference by name, and the original's instructions and branches the replays never reached. Verdict SAME, DIFFERS or UNREACHED. Several files are a batch, checked for the price of one (20 pilot files: about 4 min); a DIFFERS batch is split until the files to blame are found, and each file gets its own verdict. `--reaching`: only the cases the coverage map saw reach the functions (the same verdict, faster), for the map's 600 updates unless `--updates` says otherwise |
| `SWAP_DRAW=0` (environment) | Turns off what is otherwise the default: `swap_check.py` and `coverage_map.py` also replay the draw pass (`frame_draw_world`) after each update, with the PS2's registers mapped as memory, DMA done at once and RenderWare's interrupt handlers run where it waits; where a draw pass can't be followed, the case goes on without drawing |
| `coverage_map.py [--updates N]` | Replays every usable savestate and playthrough snapshot once with coverage over the game code; writes `research/coverage-map.md` (summary) and `.tsv` (per function: instructions and branches reached, which savestates reach it, whether the port cites it) |
| `elf_fix.py OBJ` | Reorders the old assembler's symbol table so modern `ld` reads the object (`swap_check.py` runs it) |
| `cc.sh COMPILER FLAGS SRC OBJ` | Any of the downloaded compilers |
| `build_game.py [--ours] [--layout]` | **The whole game from `src/`**: compiles every file, puts each function in its place, works out every address from the names, fills the rest (libraries, VU microcode, variables and tables, the functions that don't match) from the disc's file and compares the SHA-1: `build/game/SLUS_200.37` is the disc's file. `--ours`: our own C for the unmatched functions too (`SLUS_200.37.ours`, 11 words off). About 5 s when little changed, 35 s from nothing |
| `run_game.py [--elf FILE]` | Boots a built game in PCSX2 from power-on, starts a new game, walks Nick about in the first level and saves screenshots (`build/game/shots`). About a minute and a half |
| `match_check.py [--show] [-j N] SRC [SRC ...]` | **The check of a byte-matching file**: builds it in the match build, compares each function the export names with the original's words, and checks every address the code uses (calls and globals by name, the file's own `OWN(...)` data, the strings and tables it points at, by their bytes); then links the normal build as `swap_check.py` does. Verdict MATCH, NO MATCH, WRONG ADDRESS or BROKEN, one line per function |
| `cmp.py ELF OBJ SYMBOL ADDR --len N [--diff\|--show]` | Compares a compiled function with the original's, relocated fields masked |
| `fn.py ADDR\|NAME` | A function's disassembly with calls and globals named (register values follow the branches; `~` marks a value only some paths give), and the port's citations of it |
| `status.py [--check] [--from FILE]` | **Where every function stands**: `match_check.py` over every file in `src/` and the coverage map give each game function a state (matches in plain C; matches only with a compiler trick; the replays run all of it; the replays run part; unchecked; not written). Writes `research/status.md` (the counts by functions and by bytes, and the work lists), `build/status.tsv` (a row per function), and `build/progress.html` (via `scripts/progress_map.py`); about a minute. `--check`: whether the committed table is the tree's |
| `progress_map.py [STATUS_TSV] [-o OUT_HTML]` | Generates the offline interactive function progress heatmap (`build/progress.html`) from `build/status.tsv` |
| `callers.py ADDR` | Calls to an address, and pointers to it in the executable |
| `gpref.py ADDR` | Game-code loads and stores of a gp-relative global |
| `field.py OFFSET [ops]` | Game-code instructions with that offset, by function |
| `replay_trace.py STATE TRACE [N]` | Replays the original's level update from a savestate in the interpreter and compares the actors with the PS2's trace; its `prepare` stubs what the IOP would do (the debug console, a vblank, the sound report, and the disc reads, served from the ISO) |
| `replay_p2m2/replay_p2m2.py RUN.p2m2 MCD.ps2 OUT.jsonl.gz [--speed X] [--seconds S] [--set KEY=VALUE]` | Plays a PCSX2 input recording (made from a savestate) in a headless PCSX2 v2.9.162 and records the port's trace rows from it, as `rlh_trace.py --watch` does live. PCSX2 has no option to play one, so `play_preload.cpp` (LD_PRELOAD) calls what Tools > Input Recording > Play calls. Not yet a match for the live run (2026-11-08): MTVU on both sides, see HANDOFF |
| `replay_p2m2/compare_traces.py LIVE REPLAY` | Two traces of the same play by update counter: how many updates are equal, and the first difference |
| `disc.py` | The disc image (`RLH_ISO`, or `RLH_DATA` with `.iso` after it) read as the PS2 does: files by path, sectors by number |
| `adiff.py` | Our words beside the original's for a function that doesn't match |
| `uncovered.py ALL.txt` | The game's code that no file covers (dead words only, on 2026-12-25) |
| `permuter/` | decomp-permuter set up for this game (`README.md` there) |
| `linkhash.py OUT [SRC...]` | The md5 of each file's linked code, names resolved: proves a change left the built code alone |
| `hwtest/` | The float test for a real PS2: the FPU and VU0 operations the game uses, run on the console and in the interpreter, compared (`README.md` there) |
| `port.py` | Where the port's checkout and its R5900 interpreter are (`MAIN`, `REPO`, `R5900`; `paths.py` adds the executable). The checks run on the port's interpreter, `scripts/r5900/` there: the one copy since 2026-11-10, with the checker's additions in it (its README's "For the decomp's checker"); `RLH_R5900` points at another |

## Credits & Thanks

This project relies on many open-source tools, preserved PS2 compiler archives,
and community resources. See [`CREDITS.md`](CREDITS.md) for the full list and
acknowledgments.

## License

This project's own work is dedicated to the public domain under CC0 1.0 (see
[`LICENSE`](LICENSE)). No copyrighted game assets or binaries are included.
