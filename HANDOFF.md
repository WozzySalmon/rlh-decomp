# Handoff (2026-11-06)

For the next agent. Read `AGENTS.md` (the rules) and `README.md` (setup and
scripts) first; this page is the state of the work and what to do next.

## The owner

Mr.Bigg (GitHub WozzySalmon), Pacific time. A game developer (C++, Godot)
who reads code but isn't a Rust expert. Run Like Hell is a passion project.

- **Plain language, game effect first.** Short answers, honest, mistakes
  included. When they must choose, give a few clear options with a
  recommendation.
- **"hold on" or "stop" means stop now**: no more tool calls; say what
  state things are in. A question wants an answer, not action.
- **They decide when big work starts.** Do exactly the scope asked; ask
  before going wider. Once they've asked for big work, do it in one sweep.
- **Images inline** in replies: `![x](/absolute/path.png)`, spaces as `%20`.
- Questions wait for the end of a piece of work, each with a recommendation.

## How we got here

1. 2026-11-05: a feasibility study of a byte-matching decomp (the port's
   `docs/research/decomp-feasibility.md`). The toolchain is found: EE GCC
   2.9-ee-991111, `-O2 -G8`, `as -G0`. 7 of 8 small samples matched
   exactly; a full matching decomp was estimated at months.
2. 2026-11-05/06: match checks of about 200 functions the port relies on
   (the port's `docs/research/match-checks.md`); findings 26-36 were then
   ported.
3. 2026-11-06: **the owner chose a decomp that behaves the same instead of
   matching** ("we could do the cheap ... it would make the rest of the
   project way easier"). The slowest part is expected to be reaching every
   branch with test inputs, not writing C.
4. 2026-11-06, in the port: its R5900 interpreter got the instructions it
   lacked (COP0 Status, VU0's Q and I forms), then its machine was
   rewritten in Rust (`scripts/r5900/native/`, about 100x faster), then
   coverage marks were added. **It now replays the game's whole level
   update from a savestate exactly as the PS2 does:** from
   `c1d02a-35-robot-lure`, all 1,800 updates of the PS2 trace, all 79
   actors' positions, clips and frames equal, in 26 s.
   `scripts/replay_trace.py` here repeats that check.
5. 2026-11-06: this repository was made (private) and the study's work
   moved here from `../RLH work/decomp-feasibility/`.

## What to do next

The owner said yes to building the checker, then to the pilot after it.

### 1. The swap checker (`scripts/swap_check.py`, here)

Checks one decompiled function by replaying real play with it in place of
the original's.

- **Build:** `scripts/build.sh SRC OBJ` (the game's compiler settings).
- **Link** the object at the free memory past the PS2's 32 MB:
  - use `mips-linux-gnu-ld -EL` with a generated linker script;
  - put `.text`, `.rodata`, `.data` and `.bss` from 0x02000000; discard
    `.reginfo`, `.mdebug`, `.pdr`, `.comment`;
  - set `_gp = 0x416F70`;
  - give every undefined symbol its address from the port's
    `local-reference/ghidra-symbols.json` (`functions`: [addr, name];
    `data`: [addr, size, name], with `DAT_xxxxxxxx` for unnamed data,
    which AGENTS.md says not to write in code, so name it in a header with
    its address).
  - With `as -G0`, references to globals declared elsewhere assemble to
    absolute `lui` pairs, so the game's globals work at any address. The
    `-G8` gp-relative form is only for a file's own small statics, which
    a decomp shouldn't have.
  - The linker may object to the old object's ABI flags; untested.
- **Swap:** write `j <new address>` and a `nop` over the original
  function's first two instructions. Every caller, including calls
  through function pointers, then lands in the new code.
- **Replay:**
  - Load the savestate into two interpreters, the original and the
    swapped one, the same way `replay_trace.py` does (`r5900.RAM` grown to
    0x02200000 before constructing, `STACK_TOP` 0x021F0000, `boot=False`).
  - Call `level_change` 0x1adc70 once per update on both.
  - After each update, compare RAM `[0, 0x02000000)`, skipping the 8
    patched bytes.
  - Stop at the first difference. Report the update and the differing
    ranges, named by the nearest data symbol, or for heap memory by the
    actor whose record holds it and its offset (the port's
    `scripts/rlh_trace.py` lists actors: kinds table 0x33d9e4, next
    +0x34).
  - Also compare `v0` after each update.
- **Coverage:** `R5900.cover(lo, hi)` on the original machine, over the
  original function's range (the next function's address in the export
  ends it). `marks` holds one byte per instruction: `RAN`, `BRANCHED`,
  `WENT_ON`. Report the instructions never run, and the conditional
  branches that went only one way (decode the opcode: REGIMM, BEQ...BGTZ
  and their likely forms, BC1). Merge the coverage across the savestates
  used.
- **Inputs:** any of the 32 savestates in `../RLH work/savestates/` that
  isn't held out. **Refuse a held-out one** (keys of `[holdout]` in the
  port's `scripts/expected.toml`; read them with its `scripts/expected.py`
  `load()`). Default to a list of states and N updates each (300 updates
  take about 6 s per machine).
- **Prove the checker itself:**
  - a correct decompiled function passes;
  - a copy with one deliberate mistake fails at a named address;
  - a function the replay never reaches is reported as unreached, not as
    a pass.
  - Keep these as tests (`unittest`, synthetic where possible).

### 2. The coverage map (`scripts/coverage_map.py`)

Replay the usable savestates once, with `cover()` over the whole game code
(0x100008 to 0x1eb748). Tabulate, for each game function, the share of
its instructions and branches the replays reach. This chooses the pilot
and shows what the savestates can't test (anything outside
`level_change`'s calls: the main loop, the camera, rendering, menus,
loading). Write it to `research/`.

### 3. The pilot (about 20 functions)

- **Pick:** a mix of sizes (under 256 B, 256 B to 1 KB, one or two over
  1 KB), well reached by the replays, preferring functions the port cites
  or will need next. The port's `docs/spec.md` gives its order of work.
- **Put the shared structures** (actor, creature, animation record...) in
  `include/`, with the offsets the port already knows. Its
  `docs/research/`, `scripts/rlh_trace.py` and `scripts/rlh_state.py`
  name many of them.
- **Time every function:** writing, checking, and building inputs for
  branches the replays miss. Write it all up in `research/pilot.md`.
- **Then report to the owner** in plain words: time per function by size,
  what was slow, and an estimate for the roughly 2,000 game functions.
  Recommend whether parallel Sonnet helpers suit the rest. The owner
  decides on helpers case by case; workflows need the owner to ask.

## Facts and traps

- **The port:** `/root/projects/run_like_hell_bevy`
  (github.com/WozzySalmon/RLH-Rust-Bevy, private). Work there follows its
  `AGENTS.md`:
  - a branch and worktree in `../rlh-worktrees/`, seeded with
    `cp -a --reflink=auto ../../run_like_hell_bevy/target target`;
  - `scripts/check.sh` must pass;
  - small commits, each pushed to `main`.
  - **Adding a missing instruction to the interpreter is port work**
    (`scripts/r5900/native/src/`, plus a test in
    `scripts/tests/test_r5900.py`). The ten differential scripts'
    output must stay byte-identical.
- **Interpreter API** (`scripts/r5900/r5900.py`, see its README):
  - `R5900(elf, boot=False)` gives `mem` (a bytearray);
  - `call(addr, regs={'a0': ...}, max_steps=...)`, `reset()`;
  - `stubs[addr]` (a dict of results or a callback), `watch[addr]`;
  - `cover(lo, hi)` and `marks`;
  - registers are ctypes views: compare a whole one with `list(...)`;
  - it raises `Unsupported` on anything it can't run, including hardware
    addresses (0x10000000 and up).
  - It builds its Rust library with cargo on first use. Use `python3`:
    PyPy is slower with ctypes and lacks `zstandard` for savestates.
- **The game's numbers:** gp 0x416F70; update counter 0x410454; state
  tick 0x410490. Game code runs 0x100008 to 0x1eb747; libraries from
  there to 0x29c1ab.
- **Function names and notes:** the Ghidra export (above), and the port's
  `docs/research/function-notes.tsv` (a one-line note of each function: a
  first reading, mostly inferred).
- **Ghidra:** the MCP server `ghidra` is registered for this folder too.
  It's headless Ghidra at 127.0.0.1:8089 with every function named. Its
  rename tools rename for real, even in a dry run; use
  `strict_mode: "false"` for plain snake_case names; `save_program` after
  renaming.
- **Ghidra's mistakes:** it cut `npc_update` 0x135958 (one 3.5 KB
  function with a 46-way switch) into six pieces, so their decompiles
  start with registers set elsewhere. See the port's `match-checks.md`,
  "Ghidra problems found on the way". Decompile the whole function.
- **Data:**
  - the disc: `RLH_DATA="/root/projects/RLH PS2/RLH - Run Like Hell (USA)"`;
  - savestates: `/root/projects/RLH work/savestates/`;
  - PS2 traces: `/root/projects/RLH work/ps2-traces/<state>.jsonl`;
  - `.p2s` files are zip archives with Zstandard; the port's
    `scripts/ps2_reference.py` `read_entry` reads `eeMemory.bin`.
- **Not committed:** the toolchain (`compilers/`, `compilers-dl/`,
  `wineprefix32/`), build output, the two whole-executable disassemblies
  in `pilot/feasibility/`, savestates and anything from the disc.
- **Machine:** Debian 13 container, 24 threads, no display. `pypy3` is
  installed but not needed now.
