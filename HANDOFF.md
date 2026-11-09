# Handoff (2026-11-08)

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
- **The recording arrived (2026-11-06):** `../RLH work/playthrough
  traces/playthrough-20261106-093447.jsonl.gz` (53,366 updates, every row
  with `pad`) and its `.states/` (77 snapshots: the front end, C0D04A,
  C0D06A, C0D01A, C1D01A, C1D02A, the start of C2D03A). The older
  prologue run (no input) is no longer in `../RLH work/`.
- **Snapshots are replay cases** in `swap_check.py` and `coverage_map.py`,
  named `RUN/NAME` (`state_path`), pressing the run's input
  (`case_input`; pads and menus cached in `build/pads/`, as the trace
  takes 10 s to read). Default: every usable savestate and every snapshot,
  109 in all; a full swap check takes about 2.5 min.
- **Against the PS2:** with ID'd actors only (actors without an ID can't
  be paired), most snapshots match their trace for the first tens to
  hundreds of updates, then drift by animation frames (a frame ahead or
  behind). Inferred: the replay reuses the snapshot's frame time, the PS2's
  varies (saving a snapshot stalls PCSX2). It doesn't matter to the check,
  where both machines replay the same play.
- **Menus** (verified): `frame_draw_world` counts an update only while the
  front-end mode is 0 (0x1ad974), so while a receipt ("You Received:",
  a pickup) or a message box is up the PS2 runs `level_change` with no
  trace row, and the Cross that closed it is never recorded. In the trace
  every box lasts exactly one row. `Input.follow` closes a menu the replay
  opened where the trace's next row is back in play: the mode to 0, the
  screen stack to [0]. The close's own effects (tint, sounds, a yes/no
  answer) are not replayed. The Select menu's close leaves a state that
  sets mode 2 again every update (its fade runs in the draw pass); `follow`
  clears it each time and the world runs, as on the PS2.
- **New stubs** (`replay_trace.prepare`): `wait_vblank` 0x15c210 (one
  vblank passes) and `sound_wait_for_sync_flag` 0x15e838 (the flag set, as
  `sound_iop_report_handler` would), both reached when the game pauses.
  Replays of savestates without input still end where a menu opens.
- **Still stopping:** 2 replays on an IOP call (`sceSifCallRpc`), 3 in a
  prompt's exit (`screen46_exit`, a timed loop on a clock that never
  moves), 1 on the GS (front end). Effects still run in the draw pass and
  are never replayed.
- **Coverage now** (`research/coverage-map.md`): 1,092 of 2,701 functions
  reached (44% of the bytes), 333 completely; weapons 34 of 66, creatures
  49 of 99, lock-on 11 of 16, hits 17 of 26 (by name). Pilot pool by the
  same rule as before: 138 under 256 B, 69 to 1 KB, 11 over 1 KB.

### 3. The pilot: done (2026-11-06)

`research/pilot.md`: 20 functions (12 B to 1.7 KB), all SAME over the
109 cases; writing took 12 min, a check 2.5 min of the whole machine.
Fixed on the way (details there): the dead stack is cleared when a
checked function returns (the game reads stack it never wrote),
`AT(...)` keeps small globals out of gp-relative access and `build.sh`
fails on assembler warnings (a miscompiled delay slot), the soft-float
helpers' names are mapped, VU0 maths is reproduced with inline assembly,
synthetic cases can set memory (`research/inputs/`).

### 4. Next (the owner decides)

- **Batched checks: done (2026-11-06).** `swap_check.py a.c b.c ...`
  checks the files as one batch. All 20 pilot files: SAME in 3 min 55 s.
  With a deliberate mistake in `vec3_lerp`: blamed on that file alone,
  the other 19 SAME, in 4 min 12 s (the split replays the three cases
  that differed soonest, each to the update it differed in, then the rest
  over every case that differed, in full). For 2,000 functions, about
  100 batches: about 7 h of machine time.
- **Helpers: done (2026-11-07).** `research/helpers.md`: Sonnet helpers
  wrote 980 more functions in 12 rounds (9 hours), none DIFFERS, 24 never
  reached. Every reached game function up to 1 KB is done (1,002 in
  `src/`); the checker gained five fixes on the way. Then the 88 reached
  functions over 1 KB (5 rounds, 4 hours): all written, none DIFFERS, one
  never reached; three more checker fixes. Every function the replays
  reach now has its C (1,090 files). The tidy pass followed: every
  function declared once, in a header, all headers usable together,
  built code unchanged (`scripts/linkhash.py`). Left: the 1,606
  functions the replays never reach.
- **New play, faster checks, the draw pass: done (2026-11-07).**
  `research/helpers.md`: the owner's chapters 2 to 6 (395 cases), the
  interpreter copied here and about 25 times faster with many functions
  swapped, 16 fixes, then the draw pass, replayed after each update (the default since 2026-11-08; `SWAP_DRAW=0` turns it off)
  (1,510 functions reached against 1,269; 242 new, not yet written).
- **Next:** the 242 draw-pass functions, in helper rounds as before, checked
  with the draw pass on. Still unreached: level loading, the front end and
  menus, movies, saves.

- **Input recordings and PCSX2's patches (2026-11-08).** The owner will
  finish the game with PCSX2's Input Recording on (a `.p2m2`, every frame's
  pad, menus included, which the trace misses) beside the tracer, so pi can
  replay the play for any data later. Both sides on PCSX2 v2.9.162
  (`/root/tools/pcsx2-v2.9.162`; `pcsx2-current` points there, v2.9.111
  kept in `pcsx2-nightly`), BIOS scph39001 on both (verified).
  `scripts/replay_p2m2/` replays one headless. The first test
  (`test.p2m2`, from the boot logo) drifted: the presses came 3-9 updates
  early by the main menu, which took New Game instead of Load. Open: MTVU
  (`vuThread`) was on for both; two pi replays also differed by a tick,
  but the tracer's reads race the emulator outside play, so that is
  unproven. The owner's next test: MTVU and widescreen off, the card
  copied, recording from in-game.
- **The widescreen patch was in every playthrough snapshot** (verified):
  the owner's PCSX2 had `EnableWideScreenPatches` on, which rewrites five
  words of `camera_setup`, `ui_camera_begin` and `camera_set_view_window`
  in RAM. `camera_setup.c` and `camera_set_view_window.c` had copied it as
  the game's (the 0.75 in $f30, the divide). `replay_trace.state_ram` now
  puts the ELF's code back (the GameDB COP2 swap kept); the three files
  are SAME against it. The port's view window was already the disc's.
- **A PCSX2 hang** at an in-game cutscene in chapter 7 on v2.9.162 (any
  renderer, widescreen off): open; MTVU off is the owner's next try.

### 5. Matching trial: done (2026-11-08), the owner decides what next

The owner asked whether matching C could cover the functions the replays
never reach, since a match needs no savestates or playing. Trial in
`research/matching-trial/` (its `README.md` has the table, the compiler
rules learned and the open problems):

- 20 unreached functions with no C yet, picked at random from 16 to 456 B,
  time-boxed: **15 of the 18 real functions match** (one except for
  assembler nops, below), 3 close, 2
  not C (`entry` is crt0 assembly; `matrix_copy_rows` is a fragment of
  another function). Most matches took 1 to 5 compiles.
- None of the assemblers in `compilers/` is the game's: ours adds a nop
  after `mtc1` when the next instruction uses the partner register, where
  the game's doesn't (`creature_weapon_offset`; the README's "Assembler
  nops" has the counts). Only nops differ, so behaviour is the same;
  `mcmp.py` tolerates that case for now (the owner's choice, 2026-11-08),
  `--strict` doesn't. Open: finding the game's assembler.
- Open before a wide run: a match masks relocated fields, so it doesn't
  prove each `lui`/`jal` points at the right symbol.
- Proposed, **not decided**: a hybrid, matching first with a time box,
  "behaves the same" (`swap_check.py`) for what doesn't match. It changes
  the owner's 2026-11-06 choice and the `AGENTS.md` rule "byte-matching is
  not a goal", so ask before working that way. The trial's files declare
  globals as plain `extern` / file `static`, not `src/`'s `AT(...)`:
  reconcile that before any of them move into `src/`.
- `research/matching-trial/check.sh FILE.c` builds and gives a strict
  verdict (`mcmp.py`, strict but for those nops); `scripts/cmp.py` alone
  miscounts trailing nops.

### 6. The matching run: round 1 done, paused to find the assembler (2026-11-08)

The owner's decision (`AGENTS.md`): the functions the replays never reach are written to match byte for
byte, checked by `scripts/match_check.py` (words and every address; `include/rlh.h`'s match build: `AT`,
`AT_ABS`, `OWN`). Work list, brief and procedure in `research/matching-run/` (its `README.md`):

- 1144 functions in 63 batches. Round 1 (batches 01-05, five Sonnet helpers): **67 of 106 match**, 39
  kept marked unchecked; every file builds and links, no older file's code changed. 73 matched in all,
  with the trial's six moved into `src/`.
- **Paused (the owner):** the game's assembler differs from all nine EE GNU assemblers we have, most of
  all in writing another file's small global gp-relative in a branch delay slot (206 of 206 cases), which
  ours can't (the build fails). Probably SN Systems' (inferred). The README's "assembler search" has the
  table and what to look for; `research/matching-run/as_probe.py` tests a candidate.
- When it is found: undo round 1's workarounds (the README lists them), rerun every file with it, then
  rounds 2 to 13 (batches 06-63) with the brief as it is.

## Facts and traps

- **The port:** `/root/projects/run_like_hell_bevy`
  (github.com/WozzySalmon/RLH-Rust-Bevy, private). Work there follows its
  `AGENTS.md`:
  - a branch and worktree in `../rlh-worktrees/`, seeded with
    `cp -a --reflink=auto ../../run_like_hell_bevy/target target`;
  - `scripts/check.sh` must pass;
  - small commits, each pushed to `main`.
  - The checker's interpreter is this repository's copy
    (`scripts/r5900/`, from the port's commit c94c31cb, since
    2026-11-07): an instruction, the stack scrub, the hardware mapping and
    the interrupt calls are added here, with a test in
    `scripts/tests/test_swap_check.py`. The port's own copy is its work.
- **Interpreter API** (`scripts/r5900/r5900.py`, see its README):
  - `R5900(elf, boot=False)` gives `mem` (a bytearray);
  - `call(addr, regs={'a0': ...}, max_steps=...)`, `reset()`;
  - `stubs[addr]` (a dict of results or a callback), `watch[addr]`;
  - `cover(lo, hi)` and `marks`;
  - registers are ctypes views: compare a whole one with `list(...)`;
  - it raises `Unsupported` on anything it can't run, including hardware
    addresses (0x10000000 and up) unless the RAM is long enough for them
    to be mapped as memory (`IO_AT`, which the draw pass sets);
  - `interrupt(addr, a0, stack)` runs a handler from a watch, the
    registers put back after.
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
