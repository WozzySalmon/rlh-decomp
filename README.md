# Run Like Hell: decomp

A decompilation of Run Like Hell, PS2 US release SLUS-20037, into C that
**behaves the same** as the original's game code (not a byte-for-byte
matching build). Each function is checked by running it in place of the
original's in the port's R5900 interpreter, from real savestates, and
comparing the game's memory.

It exists to make the port easier: the native Rust/Bevy port in
`../run_like_hell_bevy` (github.com/WozzySalmon/RLH-Rust-Bevy) reads the
original's rules, and checked C with real structure layouts is easier to
read than Ghidra's output.

**This repository holds the game's code. It stays private.** Nothing here
goes into the port's repository or anywhere public.

## Layout

The state of the work and what comes next: `HANDOFF.md`.


| Path | What |
|---|---|
| `scripts/` | Build and research scripts (below) |
| `research/` | The feasibility study's notes and logs (2026-11-05): the toolchain search, the samples, the candidates |
| `pilot/feasibility/` | The feasibility samples and the first two matched functions (`creature_reaction_update`, `collision_trace_ray_surface`) |
| `pilot/match-checks/` | The reconstructions behind the port's `docs/research/match-checks.md` |

The findings themselves are written up in the port, in
`docs/research/decomp-feasibility.md` and `docs/research/match-checks.md`.

## Setup

- The compilers come from decomp.me's public archive
  (`github.com/decompme/compilers`, release `compilers`): unpack each into
  `compilers/<name>/`. The one that matches the game is
  `ee-gcc2.9-991111`; `ee-gcc2.96` supplies the assembler `cc.sh` uses for
  the others. The 2.95.x builds are Windows programs and run under Wine
  (`wineprefix32/`, 32-bit; Debian needs the `i386` architecture and
  `wine32:i386`). Neither folder is committed.
- `RLH_DATA`: the extracted disc's root (for `SLUS_200.37`), or `RLH_ELF`
  for the executable itself.
- `RLH_PORT`: the port's checkout, if it isn't `../run_like_hell_bevy`. Its
  `local-reference/ghidra-symbols.json` (from its
  `scripts/check_addresses.py --export`) names the functions and data.

## Scripts

| Script | What |
|---|---|
| `build.sh SRC OBJ` | Compiles one file the way the game was built: EE GCC 2.9-ee-991111, `cc1 -O2 -G8`, `as -G0` |
| `cc.sh COMPILER FLAGS SRC OBJ` | Any of the downloaded compilers |
| `cmp.py ELF OBJ SYMBOL ADDR --len N [--diff\|--show]` | Compares a compiled function with the original's, relocated fields masked |
| `fn.py ADDR\|NAME` | A function's disassembly with calls and globals named, and the port's citations of it |
| `callers.py ADDR` | Calls to an address, and pointers to it in the executable |
| `gpref.py ADDR` | Game-code loads and stores of a gp-relative global |
| `field.py OFFSET [ops]` | Game-code instructions with that offset, by function |
| `replay_trace.py STATE TRACE [N]` | Replays the original's level update from a savestate in the port's interpreter and compares the actors with the PS2's trace |
