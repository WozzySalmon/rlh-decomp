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

### 1. The swap checker: done (2026-11-06)

`scripts/swap_check.py`, with its tests in `scripts/tests/` (15, about 3 s;
README.md). What it does is in its docstring. Decisions on the way:

- **The old assembler's objects** have a symbol table modern `ld` refuses;
  `scripts/elf_fix.py` reorders it (code untouched: the linked words equal
  the object's but for the relocated ones).
- **`build.sh` now preprocesses** with the release's own `cpp` and
  `-I include`, and shows compile errors (it used to hide them). The code
  it makes is unchanged.
- **Unnamed globals** get a name in a header with `AT(0x...)` after it
  (`include/rlh.h`); the checker links that name to that address. First
  ones: `world_sections` (`include/world.h`), the trig tables
  (`include/maths.h`).
- **Coverage counts only compared updates**: an update the original
  stopped in adds none. Words after a function's last `jr ra` and delay
  slot are listed apart, not counted (Ghidra's boundaries leave padding,
  or another function's code, there).
- **v0** is compared for the level update; a synthetic case of a void
  function turns it off.
- **First runs:** `src/matrix_identity.c` and `src/collision_trace_ray_surface.c`
  are UNREACHED by the level update in every usable state. The fixture
  `anim_clip_length` is SAME over all 12 states that run 300 updates
  (23 s for 32 states on 24 threads), and a copy that halves the clip
  length DIFFERS at update 20 of the robot-lure state.

**The interpreter's gaps, fixed (the owner's yes, 2026-11-06).** 20 of the
32 states used to stop early, on `psubb` in libc's `strlen` and `vrnext`
in `effect_create`. The port's `c94c31cb` added VU0's random register R
(`vu_r`; `ps2_reference.vu0_random` reads a savestate's) and the byte-lane
MMI ops of libc's string routines. The replays here also load R and make
the game's debug `printf` a sink (`replay_trace.prepare`: its DECI2 write
waits on the IOP forever otherwise). **All 32 usable states now run 600
updates** (91 s for the set).

- R's rule is PCSX2's, and checked: from each savestate's R the rule
  reaches the next one's of the same play session in 14k-85k steps, of a
  2^23 - 1 cycle; with other tap bits it mostly doesn't reach it at all.
- Known, not this tool's problem: replays drift from the PS2 traces in
  many states from the first updates (Nick walks where the PS2's idles:
  the replay keeps the last pad reading, read outside `level_change`;
  inferred). Both machines of a swap check see the same, so it doesn't
  matter there. Rendering (`pexew`, `ppacw`) and MPEG MMI ops are still
  missing, outside the level update.

### 2. The coverage map: done (2026-11-06)

`scripts/coverage_map.py` wrote `research/coverage-map.md` and `.tsv` (32
states, 600 updates each, 23 s).

- **522 of 2,701 game functions are reached** (25% of the game code's
  bytes; 107 completely). Small ones are reached best: 80% of their
  instructions run, against 31% for the 52 reached functions over 1 KB.
- **9 of the 32 savestates were taken with a menu, help box or thought up**
  (front-end mode 0x41045c = 2): `level_change` skips the world then, and
  only the front-end, outside the level update, closes it. They reach
  42-51 functions each. Retaking them just after the box closes would make
  them useful (the owner's call).
- **Never reached:** combat (shooting, projectiles, ammo, hits, gibs, lock-on),
  creatures' sight, rendering, loading, menus. Combat is likely missing
  because the replays keep the last pad reading (inferred), and in these
  states Nick isn't firing.
- **Pilot pool** (reached, at least 90% of the instructions run and half
  the branches both ways, cited by the port): 43 under 256 B, 21 from 256 B
  to 1 KB, 2 over 1 KB (`body_collide_walls`, `camera_follow_probe`).

### 2b. Recorded input (2026-11-06)

The owner will record chapters 0 to 2 again with the port's
`rlh_trace.py --watch OUT.jsonl.gz --snapshots SSTATES 30` (a trace, and a
savestate every 30 s, as their prologue run in `../RLH work/playthrough
traces/`). Before that, at their request:

- **The port's trace rows now carry the controller input** (`pad`, port
  `d07478b2`): the 20 bytes `scePadRead` gave controller 1 that update
  (buffer 0x350518, read by `pad_update_ports` 0x1ab9c8 at the start of
  `level_change`). It doesn't slow the tracer (the owner's condition): the
  batch read is 35-55 us with or without it, a row about 2.8 ms either way.
- **`replay_trace.Input` presses it again** in a replay. Checked in PCSX2
  (c0d06a-19, walking; the trace is `../RLH work/input-test/`): 1 transient
  5 cm row in 66, where without it Nick drifts from update 34.
- **To do when the recordings arrive:** take the snapshots
  (`u<update>-<level>.p2s`) as replay cases with their trace's rows as
  input, in `swap_check.py` and `coverage_map.py` (both still read only
  `../RLH work/savestates/`). The prologue run's 42 snapshots can join too
  (no input in that trace: it predates `pad`).
- **What replays still can't do:** a message box or menu (front-end mode 2)
  freezes the world and only the front-end, outside `level_change`, closes
  it, so a replay stops being useful at the first box. Effects
  (`effects_update`) run in the draw pass (`frame_draw_world` 0x1ad7f8), so
  the replays never run them. Running the front-end and the effects in the
  replay would cover both; not started.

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
