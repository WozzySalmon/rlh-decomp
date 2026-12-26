# Handoff (2026-11-08; section 10 brought up to date 2026-11-18)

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

### 6. The matching run: done, with the game's assembler (2026-11-08 to 09)

The owner's decision (`AGENTS.md`): the functions the replays never reach are written to match byte for
byte, checked by `scripts/match_check.py` (words and every address; `include/rlh.h`'s match build: `AT`,
`AT_ABS`, `OWN(address, declaration)`). Work list, brief and procedure in `research/matching-run/` (its
`README.md`):

- 1144 functions in 63 batches. Round 1 (batches 01-05, five Sonnet helpers): 67 of 106 matched with the
  old assembler; every file builds and links, no older file's code changed.
- **The game's assembler is SN Systems' `ps2eeas` 1.8.19.316** (in `compilers/ee-gcc2.95.2-273a`), found
  after a pause for it: it alone has the game's delay-slot rule (another file's small global gp-relative in
  a delay slot), and its nops and 64-bit constants are the game's. The match build uses it under Wine; the
  normal build is unchanged (`linkhash.py`, all 1507). **76 of the 112 files match**, none tolerated.
- Round 1's workarounds are undone (the README says how).
- **Round 2** (batches 06-10, the first with `ps2eeas`): 99 of 124 match, 24 kept unchecked, 1 not C. All 176
  matched files so far still match. `match_check.py` now accepts a function that ends before the export's range
  (another routine merged into it); `AT` is gone from function prototypes (it put a definition in `.data`).
- **Round 3** (batches 11-15): 87 of 110 match; 263 matched so far. Three big functions of batch 11 got only a
  few runs (the README lists them): a second pass later.
- **Round 4** (batches 16-20): 78 of 96 match; 341 matched so far. The menu screens' block at 0x2ef960 is one
  global now, `menu_block` (a union of their views; it had five names).
- **Round 5** (batches 21-25): 85 of 102 match; 426 matched so far.
- **Round 6** (batches 26-30): 74 of 105 match; 500 matched so far.
- **Round 7** (batches 31-35): 43 of 71 match; 543 matched so far. `names_check.py` (one name per address, one
  prototype per function) is the lead's step 3 now, and the helpers run it before replying.
- **Round 8** (batches 36-40): 87 of 116 match; 631 matched so far. Six wrong `void` returns and `journal_goals`'
  size fixed by the lead turned eight files into MATCH.
- **Round 9** (batches 41-45): 48 of 75 match; 679 matched so far.
- **Round 10** (batches 46-50): 43 of 60 match; 722 matched so far.
- **Round 11** (batches 51-55): 34 of 64 match; 756 matched so far. `-mmemcpy` ruled out for the game.
- **Round 12** (batches 56-60): 75 of 88 match; 832 matched so far. Never `"+r"` in inline asm (the brief).
- **Round 13** (batches 61-63): 24 of 27 match, and `game_exit` (round 2's NOT-C) is C and matches.
- **The run is done:** 851 of the 1144 functions match; the 293 others are in `src/`, marked UNCHECKED with how far
  off. The README's "The result" has the counts and what is open for a second pass.
- **Second pass** (from 2026-11-09): the 293 again, by DeepSeek helpers, checked by `gate.py` (the README's
  "The second pass"). **935 of 1150 match** after batches 001-104; 105-118 (the 17 largest) stopped on the
  OpenCode Go usage limit and wait for a rerun. The README lists what is open and the near misses.

### 7. The byte-match check over every file, and the backup (2026-11-10)

Asked for by the owner after a review of the workflow (done from big-boi, over ssh).

- **353 of the files written for the replays match byte for byte as they are**, and say so on their first lines
  (`MATCH, 2026-11-10, adopted`): `scripts/verdict.py --adopt src/*.c`, about 20 s, safe at any time (it touches
  only files with no verdict). `gate.py`: 1288 of 1503 match. It is the lead's step 5 after each round now
  (`research/matching-run/README.md`, "The files written for the replays that match", with the counts).
- **Where the 2,701 game functions stand: `research/status.md`**, generated by `scripts/status.py` (the owner's
  yes, 2026-11-10), from `match_check.py` over every file and the coverage map. Today (the map of 2026-11-08):
  1,534 proven on every path (1,311 matching, 223 more whose every instruction and branch the replays run), which
  is 57% of the functions but 22% of the bytes, as the proven ones are the small ones; 818 SAME on the paths the
  replays reach, part of them never run (51% of the bytes); 193 written and unchecked; 149 not written (drawing
  code mostly); 7 with no file of their own on purpose (`research/status-notes.tsv`). Regenerate it after a round
  (the lead's step 6); `status.py --check` says whether the committed table is the tree's.
- **What is in no git repository is copied to NasPool every night** at 04:30, under `/mnt/nas/backups/`
  (pi's `/usr/local/sbin/rlh-work-backup`, run by `rlh-work-backup.timer`): `../RLH work` (`rlh-work`), the two
  Ghidra projects (`/root/tools/ghidra_proj` as `rlh-ghidra-proj`, `/root/tools/ghidra-mcp/projects` as
  `rlh-ghidra-mcp`) and the port's `local-reference/` (`rlh-local-reference`). Each has `current/` (the copy),
  `changed/DATE/` (the older version of any file that changed) and `last-success`. Nothing is ever deleted
  there. The first copies were compared with their sources by checksum. The Ghidra server may hold its project
  open during a copy: `changed/` is the way back from a copy that caught a save half done.
- **A checkout of its own for each helper** (the owner's yes, 2026-11-10): `gate.py tree NNN`, then `gate.py
  collect` (`research/matching-run/README.md`, "The second pass"; the helpers' brief names the tree as the working
  directory, and so does `.pi/APPEND_SYSTEM.md`). Give each helper its tree's path in its task.
- **One copy of the R5900 interpreter, the port's** (the owner's yes, 2026-11-10; the port's `42e1a5f7`). This
  repository's copy (`scripts/r5900/`, from 2026-11-07) is gone: its additions (the scrub, the memcmp, the
  hardware as memory, the handlers, PEXEW and PPACW) are in the port's `scripts/r5900/`, and the scripts load it
  from there (`scripts/port.py`: `R5900`, or `RLH_R5900`). Change the machine in the port, by its rules; its
  `scripts/r5900/decomp_check.sh` runs this repository's tests on a port worktree's interpreter, and its
  `checks_for.py` calls for it. Checked on the move: the trace check from `c1d02a-35-robot-lure` (1798 updates,
  0 with differences, the same 24 s), the 54 tests, a replay check's output word for word.
- **decomp-permuter on the UNCHECKED functions** (the owner's yes, 2026-11-10): `research/permuter/` (its
  `README.md`; `permute.py`). It runs on this compiler (the match build, about 110 tries a second on 20 threads);
  its score can't be the verdict here, so `permute.py judge` counts the words with `match_check.py`'s compare.
  The first batch (all 215, 300 s each, 19 hours) the owner stopped; then the 84 within 20 words at 60 s each:
  **23 had every word matching, 20 came closer, 41 no closer** (the permuter's README, "The first runs";
  `research/permuter/results.tsv`, `tries/`). **The 23 are in `src/` and MATCH** (the owner's "submit the 23"):
  `minimise.py` cut each try to the changes the match needs, and those were written into the files by hand, a
  comment on each; `gate.py check` passed, 1311 of 1503 match, one commit a function. Six were a declaration
  (`FlushCache` returns nothing, which matched four at once). The inline-helper fault (three functions searched
  from the wrong start) is fixed. Left: a longer run of the 20 that came closer; the 131 more than 20 words off.
- Proposed, **not decided**: play aimed at the 818's unreached branches (`research/status.md` lists them, the
  port's cited ones first).

### 8. To the end of the functions (from 2026-11-11)

The owner: "keep going till you reach the end of all functions or something huge comes up"; DeepSeek helpers
first, Sonnet helpers (effort high) when the OpenCode Go limit hits; one full Claude reset is in hand.

- **Pass 2's round 11 again** (batches 105-118, the 17 largest): 1 match, 12 closer (`research/matching-run/README.md`).
  1312 of 1503 files match.
- **The writing run** (`research/write-run/`: `work.tsv`, `brief.md`, `results/`): the 149 functions with no C,
  all reached by the replays, 54 batches `w01`-`w54` of neighbours. Each new file matches, or carries no verdict
  and is SAME by `gate.py swap`. `gate.py` takes a batch `wNN`, allows the new files its list names, and merges two
  trees' additions to one header (`--union`, a warning). `verdict.py --adopt FILE --why written` sets a new
  file's MATCH. Tested by the lead with `camera_far` and `mem_free_any` (both MATCH).
- **Then, the owner's order:** match the 818 the replays run only in part (closest first; the permuter on the
  near misses), then a third pass on what still doesn't match.
- **2026-11-12, the packet check.** The swap check now also compares the scratchpad and every DMA transfer the
  draw pass sends (the port's r5900 DMA log, `DMA_LOG_AT`; `scripts/dma_diff.py` shows the differing words of
  one transfer). False alarms fixed on the way, in the port (`97f6d87a`, `307020c9`): a chain walk stops on a
  word that isn't a tag, skips spans in code, and hashes a word holding a swapped function's return address or
  a stack address as 0 (`DMA_MASK_AT`; the game copies saved return addresses into uploaded data). Checked with
  two deliberate packet faults in `fx_static_node_render`, both caught. **Every replay-checked file was
  rechecked with it** (they were proven before it existed; done 2026-11-13, `build/trees/recheck-out/`, 12 chunks of
  60): all SAME after the fixes below; in 9 replays the original itself stops early at the step limit.
- **2026-11-12, the writing run's round 1:** 15 of 16 new files SAME (committed); `shadow_draw_projected` sends a
  stack address where the original sends a record's (a helper is on it, tree `wsdp`). Round 7 mixes the two runs:
  w15-w21 and r085-r091.
- **2026-11-12, replay-match rounds 1-6 (r001-r084):** about 85% of the functions tried match; 1633 files match.
- **2026-11-12, header fixes from what the helpers kept finding** (`80824d1`): `sndcmd_arg` takes a `short`;
  `scripts/own_fix.py` declares each file's gp-relative globals `OWN` (25 more matched at once); `ACTOR_DATA` in
  `actor.h`; `scripts/void_scan.py`. The briefs list these first.
- **Compiler nudges (the owner, 2026-11-12):** register pins and empty `asm` statements are allowed as a last
  resort, with a `/* nudge: ... */` comment; `status.py` counts the matches that use one, and a later pass tries
  to replace them with plain C. Pasting the original's instructions as `asm` stays banned.
- **`gate.py propose` merged against the wrong base** (fixed, `gate.py` 2026-11-12): a proposal from a tree started
  before a header change undid that change. `collect` now records the tree's start in `proposal/BASE`.
- **2026-11-12/13, what the packet recheck found: registers that leak into packets.** A draw function can spill a
  caller-saved register into an unwritten pad word of a GS packet in the scratchpad (`0x700000xx`), or `sprintf`'s
  varargs save area copies one there. So a function that leaves a different value in `$t3` or `s3` changes a
  packet even when everything it means to do is the same. Fixed by making it leave the original's value (a match,
  or a marked pin): `shadow_draw_projected` (s3), `bolt_instance_setup` and `bolt_node_write_draw_params` (`$t3`),
  `effect_depth_sort` (`$t3` = the count), `frame_draw_world` (a helper is on it, tree `fdw1`). The briefs now say:
  never pin a value that lives across a call to a caller-saved register (`$1`-`$15`, `$24`, `$25`, `$f0`-`$f19`).
- **`weapon_lock_on` reads stack it never writes:** on a water hit it hands `impact_sparks` a vector it never
  sets, so the sparks depend on old stack. It is in `swap_check.py`'s `GARBAGE_READERS` (the dead stack is
  cleared at entry in both machines): `research/recheck/weapon-lock-on-garbage.md`.
- **AT or AT_ABS is per global.** Two blanket switches each broke about 30 matches (all 169 candidates; the
  colour arrays). Only the globals whose address the game builds itself take `AT_ABS`: so far
  `water_no_hit_value`, `journal_heading_colour`, `keypad_text_colour`, `continue_colour`.
- **A correction:** the message of `10b8c53` says "32 new functions (17 match)"; it was 26 new, 15 match.
- **Long jobs** (over 2 hours) run as services: `scripts/bg.sh NAME COMMAND...` (log `build/bg/NAME.log`, then
  `build/bg/NAME.done`); the harness stops background shells at their time limit, with everything they started.
  A bare `systemd-run` service has no HOME (so no GitHub login: git can't find `/root/.gitconfig`), no `RLH_DATA`
  and no `RLH_PORT`; `bg.sh` sets all three, so a job can push.
- **2026-11-13, the writing run is done: every function has C** (`dfccd65`; `research/status.md`): 2701
  functions, 1888 match (84 with a nudge), 2096 proven on every path (78%), 405 SAME on the paths the replays
  reach, 193 written but unchecked (the replays don't reach them and they don't match), 0 not written.
- **The owner's end goal (2026-11-13, `AGENTS.md`):** every function byte-matched. Next: the matching run over
  the ~800 that don't match (the 193 unchecked, the 405 checked in part, the 208 replays-all), on DeepSeek
  helpers once the OpenCode Go limit resets (2026-11-15). No replay checks in it (the owner, 2026-11-13): helpers
  use `match_check.py` only, and a header proposal that changes a non-matching file's code is dropped, not
  replay-checked (`research/replay-match/brief.md`, rules 4 and 6).
- **Matching-run tooling (2026-11-13):** `gate.py check` is incremental (only changed files and the users of a
  changed header are rebuilt and matched; `--full` for all; 2.5 s against 38 s); `collect` drops a declaration
  line two trees both added to a header, and the gate fails on a global declared twice. Run limit: a function
  over 60 words off gets 15 match_check runs, not 40; helpers list those in their results' "Far off" section as
  `NAME: KIND: ...`. **The lead's step:** after each round, group the Far off lines by KIND and cause; for a
  cause shared by several functions, launch one helper to study it across them and write the lesson into the
  brief (the VU0 distance shape is the model), then give those functions to a later batch.
- **2026-11-13, the permuter over every function within 60 words (fast search, 268 functions, 4.9 h):** 50 matched
  in every word and are in src/ as matches (`9310cb1`; 1938 of 2126 verdict files match). Their changes are
  nudges, marked `/* nudge: ... */`: temporaries, empty `do { } while (0)` blocks, store order, and three
  return types (`effects_update`, `health_item_init`, `special_item_init` are void). `gs_reg_set` really
  returns int, but declaring it so in hud.h changes frontend_draw, screen_quad_draw_textured and sparks_draw
  (replay-checked, not matching), so beam_draw_all and fx_quads_draw cast the call instead; the same for
  light_current_colour (light_set_ambience_colour) and RwRenderStateSet (overlay_atomic_render). **156 more came
  closer:** their tries are in `research/permuter/tries/NAME.c` (the words off in each file's first line), the
  matching run's helpers start from them.
- **Two more packet leaks of the frame_draw_world kind, both fixed:** `flashes_draw` (fld1: its frame 16 bytes
  short, then t1 left different for beam_draw_all). A helper's sample of a few replays missed both; only the
  gate's full `--reaching` run caught them. Never accept a SAME from a sample.
- **`match_check.py` (04d1d83):** a file-local function right after an export function, inside its range, is
  compared as part of it (screen_sprite_draw's sibling routine at 0x1d1160).
- **Loose ends for later:** `actor_send_message` returns void (three files cast it); `gs_reg_set` returns int and
  `mem_report_usage` takes two ints (w41's notes); `WorldSection.box_min`/`box_max` are RenderWare's sup/inf, the
  other way round (w49); `Beam.zero_58`/`zero_38` and `FlashRecord.unknown_2c`/`unknown_30` are floats; 0x410a08
  (section_read_from_archive's data/size pair) has no name.
- **2026-11-14, the Sonnet matching run, stopped for usage (the owner):** 2111 of 2258 verdict files match. Batches
  r443 to r584 are done or collected (`research/replay-match/results/`); work.tsv runs to r908 (r878 to r908: the
  permuter's 122 closer ones, start from their tries). Left unfinished, their trees kept with any half edits:
  r577, r581, r585, r586, r587 (start a helper in the same tree, told to check the edits first; gate.py collect
  only after a results file exists) and near1 (finding each near miss's best saved file; its list is in
  `build/trees/near1/later.txt` and the 33 lines in `build/trees/near1/nearmiss-list.txt`).
  Tooling added: `gate.py collect` skips symlinks (a helper's link loop copied 11 GB); `make_batches.py
  --permuter`; `permute.py run NAME --from FILE` (start from a helper's best attempt: goals tab 2 words to a match).
  Next: the permuter `--from` over the near misses (best files in build/pass2/rNNN/: screen_quad_draw_textured 9,
  sound_occlusion_update 5, ingame_menu_journal_tab_draw 8, player_add_inventory_item 6, effect_zone_test 14,
  ammo_steer_to_target 18, boss58_retreat_contact_bounce 28, boss58_phase_attack 24 ...). Held back: r552's hud.h
  change (hud_lerp_colour's float third, hud_armour_colour AT_ABS) matches hud_armor_draw but changes
  hud_health_draw; retry when that matches. Behaviour fixes found while matching (the old C was wrong):
  swarm_launch's cosine 0.999, movie_player_loop yields every pass, ingame_menu_models_init's copy order,
  card_build_save_slot_list's fill loop braces, screen46_draw's panel y -0.136.

### 9. The matching run on DeepSeek again (2026-11-14 to 15)

- **2026-11-15: 2185 of 2701 functions match** (`research/status.md`); 509 left: 102 replays-all, 263
  replays-part, 144 unchecked. Batches run to r822 (and the group trees `rfam1`, the node-instance family, and
  `rpack1`, the float-quad pack group); next new batch r823.
- **Behaviour fixes in unchecked files** (the old C was wrong; each commit names the original's address):
  boss58_phase_hide's 0.995, particle_missile_exhaust's cosine, model_create_mesh_clump's first material,
  iris_door_build_mesh's frame ring corners, player_scope_camera's 0.20943953. `gate.py check --behaviour-fix
  --lead` commits such a fix in a file that doesn't match yet.
- **Waiting on the owner:** two behaviour fixes in replay-checked files, each needing one `gate.py swap`:
  shadow_draw_blob loads "circle.bmp" (ours "s_circle.bmp"), and sound_track_frame keeps the flags mask 0x27FF
  (ours 0xFFFF67FF).
- **The lead's notes moved** (2026-11-15) from `build/trees/near1/` to `build/lead/`, then
  (2026-12-23) to `research/lead/`, in git: `later.txt` (near misses
  with their start files in `research/lead/nearstart2/`, the shared-cause groups, held proposals, loose ends),
  `nearmiss-list.txt`, `rows.txt`. The packet recheck's output is now `build/lead/recheck-run/recheck-out/`.
- **Permuter run `rlh-nearperm2`** (service; log `build/bg/nearperm2.log`, done when `build/bg/nearperm2.done`
  exists): creature_follow_path_target matched in every word, inventory_find_weapon 8 to 2,
  sound_occlusion_update 5 to 1. Apply those when it ends, committing the tries first.
- **After every function matches** (the owner, 2026-11-14): a readability clean-up: name the raw numbers,
  shorten each file's long first comment line, rename `unknown_*` fields, and replace pins, empty `asm`
  statements and `goto`s with plain C wherever match_check.py still says MATCH.

### 10. Matching to 2566, then the clean-up (2026-11-16 to 18)

- **2026-11-18: 2566 of 2694 functions match byte for byte** (95%; the 7 "inside" entries of
  `research/status.md`'s 2701 are jump-table cases or not C). 128 don't: about 72 big ones (400+ words) that the
  owner will match with a big model themselves, and about 56 small or medium ones, the hard tail (the replay-match
  batches ran to r2140; `research/replay-match/work.tsv`). Don't start new helper rounds on the big ones.
- **Helpers:** both OpenCode Go DeepSeek accounts are out until about 2026-11-22 (test with a one-line `pi -p`
  first). Meanwhile the free `opencode-go/hy4-flash-free` model through Pi (provider `pi`) does the work. No
  Claude (Sonnet) helpers. think and lap-boi take extra helpers through `research/lead/remote.sh`; for
  `delegate_task` there, `environmentId` and `projectId` go inside `target`.
- **The clean-up runs now** (the owner, 2026-11-18, changing "only after the matching"), on matching files and,
  with the built code unchanged (`scripts/linkhash.py`), on the others. Each change keeps MATCH, or the same
  linkhash. The brief: `research/lead/cleanup_brief.md` (jobs goto, unknown, numbers, offsets, ties, fields, misc);
  collect a batch with `research/lead/collect_clean.sh NAME "MESSAGE" "MODEL"`. Done: gotos (c001-c029: 343 to 110,
  each left one measured), `unknown_*` fields (u001-u030), named numbers (n001-n006: render states, actor
  messages, actor kinds, player, NPC and creature states), raw offsets (o001-o005), pins and empty asms the
  match doesn't need (p001-p030), unused locals, first lines wrapped, `"+m"`/`"+r"` asm operands in the tied
  form through `Vec4f` (t001-t002; only `water_contact` keeps one), header fields from the offsets left
  (f001-f003), and single-file items (m001-m002, c030-c035). Lessons: give each header to one helper only (f001
  to f003 named the same words three ways); `gate.py collect` merges against the tree's start.
- **Open owner questions** (`research/lead/later.txt`): a `text_clip` record over the four clip edges (a second name,
  as `text_clip_saved`) to replace text_draw_run's and text_align_width's literal-address reads (held in
  `research/lead/held/lead4/`); formation_free_slot's raw high-half constant; player_build_input's `stick_prev1_gp`; whether
  to merge variables pinned to one register (77 files; the lead advises not). Header changes that move a
  non-matching big function's code (actor_send_message void, player_find_lock_target's fifth argument, ...) wait
  for the big-model run.
- **Functions hidden in another's range with no C of their own** (ammo_defaults' 19 routines inside
  weapon_message, static_node_instance inside static_bridge): matching work, not clean-up; `match_check.py`'s
  "the export's range runs N words further" lines list the candidates.

### 11. Where it stands, and the lost build/ folder (2026-12-23)

- **2618 functions match (57 of them built as C++), 30 more only with a compiler trick (most by a `volatile` vector or block that is probably the
  original's own: each has a note in its header); 46 don't match** (`research/status.md`, regenerated 2026-12-24).
- **49 matched on 2026-12-23**, 33 by whole-vector inline helpers and 16 by reading the original's frame as C++ scopes and
  inline helpers. `research/replay-match/brief.md` has the rules found, from "Vector maths goes through" on: read them
  before starting on a function; `research/lead/variants/` tries versions quickly. Every function left was also tried as
  C++ as it stands, and with 16-byte vectors: none matched, so each needs rewriting by hand.
- **12 more after those, all big ones (330 to 688 instructions):** weapon_lock_on, player_scope_camera, fire_update,
  ammo_message, vermin_explode, weapon_shot_trail, prop_beam_update, weapon_projectile_first_update,
  creature_death_blast, ammo_detonate, egg_sack_burst, creature_death_spawn. Three headers were wrong and held all of
  explosion_spawn's and beam_create's callers back: colours go by value, and the parameters were in another order.
- **48 more on 2026-12-24**, among them actor_draw, creature_update, creature_message, npc_message, player_message, player_state_machine,
  boss57_melee_phase, boss5a_update, body_resolve_contact, body_pair_push_vector, beam_update_all, lightning_update, water_contact,
  shadow_draw_projected, shot_smoke_streak, impact_sparks, special_fx_update and particle_trail_emit (240 to 1575 instructions). The recipe: draw up
  the original's stack slots, write its vectors in blocks and whole-vector inline helpers, make each step a do-while macro where the original
  finishes it before the next, take the cases in the original's address order, then try versions.
  Next by it: script_run_actions, camera_track, water_update, water_ripple_step, water_grid_create, collision_segment_box_entry,
  bsp_build_from_geometry, and the sound functions (the voice's flags look like bit-fields; that may help sound_update, sound_out_of_range and
  sound_descriptor_volume too). Closer versions than `src/` are in `research/lead/nearstart/`: weapon_message (13 words) and creature_on_hit (15) match that
  closely only as C++, so `src/` builds them as C; emitter_spawn (175), sound_positional_falloff (286) and capture_copy_framebuffer (34; 294 in `src/`) are not replay-checked, so `src/` keeps
  the checked ones.
- **39 more later on 2026-12-24**, small and mid-sized near misses (19 to 377 instructions): mostly by writing the plain, obvious C, and by giving fields their true
  types (enums, and shorts that are halves of whole words). The rules are at the end of the lessons in `research/replay-match/brief.md`. Still off after
  many tries: goal_list_draw (9 words), automap_paint (7), bfg_make_dart_gun (8, registers only), actor_send_message (4), spawn_copy_dead (6),
  actors_free_deleted (5, in `research/lead/nearstart/search/`), light_phase_intensity, emitter_run_init and effect_instance_alloc (3 each),
  decal_draw (12), inv_quick_slots_draw, ambience_for_actor (33) and fx_bsp_draw_back_to_front (10).
- **The packet writers, 2026-12-24**: static_bridge, bolt_node_render, world_material_bridge, overlay_node_render and fx_static_node_render
  match (423 to 973 instructions), and fx_pipeline_node_instance, overlay_node_instance and fx_static_node_instance before them. They share
  `include/packet.h`. fx_mat_bridge (8 words) and fx_pipeline_node_render (38) are left: only the registers of the zero words that pad the blend
  registers, which break the rule the five matched ones follow (brief.md, "16 bytes of zero"); start files that show each half of it are in
  `research/lead/nearstart/`. The scratch quad is `volatile` in four of them: the original leaves a jump's slot empty before its stores, which
  GCC does only for a volatile one, so it was written so (inferred); they stay counted as forced, each with a note
  saying so in its header (the owner, 2026-12-24: "mark it and move on").
- **17 more after the packet writers, 2026-12-24**: decal_draw, mem_tracking_add, player_aim_input, journal_list_input, render_engine_init,
  trigger_test, sound_actor_active, ammo_release, creature_dodge, decal_blend_state_set, sections_draw_portals, screen63_input,
  scope_offset_gauge, light_phase_intensity, sparks_draw, water_ripple_mesh and sparks_update (44 to 477 instructions). Nearly all by throwing the
  old text away and writing it plainly, or by a field's true type; the signs to look for are in `brief.md`, from "Plain rewrites, 2026-12-24" on.
  Closer: shadow_receivers_instance 10 to 7, rumble_large 15 to 13, text_draw_glyph 25 to 21. Tried and stuck, with what is known:
  - actor_select_lights (21): its 0.0 moves out of the last loop, which is 1 to 3 internal instructions too short (`lc.py`).
  - shadow_receivers_instance (7): the loop's `i = 0` must keep its note as a constant, which GCC's combine pass drops.
  - creature_chase_check (5): two branches keep empty slots as if v0 were in use. special_fx_table_find (22): `found` needs a higher priority; two
    nested do-whiles give it, but add one padding instruction. bolt_spawn (4, or one register, a0 for a1, written plainly).
  - goal_list_draw (9): the -1 of the division by 16 is alive over more than one block in the original.
  Not yet rewritten plainly: inv_items_draw, effect_set_matrix (needs its flags as bit-fields), level_data_load, level_world_load, iris_door_build_mesh,
  weapon_lob_for_creature, weapon_message, the anim_compressed pair and the big ones above. menu_view_init's empty loops look like C++ array
  constructors (inferred).
- **21 of the big ones, last on 2026-12-24** (102 to 1155 instructions): level_data_load, level_world_load, iris_door_build_mesh, water_init,
  water_grid_create, water_update, water_surface_rebuild, pad_update_ports, scene_mgr_update, anim_update, collision_triangle_sphere_test, the two
  collision_clip_polygon_band ones, collision_segment_box_entry, sound_out_of_range, sound_positional_falloff, sound_descriptor_volume,
  sound_track_frame, emitter_spawn, effect_set_matrix and decal_add. The rules are in `brief.md`, down to "After a header change".
  Closer texts in `research/lead/nearstart/`: sound_update (3 words; two causes, both written down there), weapon_lob_for_creature (11, as C++),
  card_list_save_dirs (122), water_ripple_step. Tried again and stuck: actor_send_message (4), effect_instance_alloc and emitter_run_init (3).
  Next: broken_door_dent and broken_door_make_panel, bsp_build_from_geometry, player_build_input, actor_draw_pass, movie_subtitle_draw_text_line,
  rwsky_light_pipeline_build_packet, capture_copy_framebuffer (34 in nearstart/), inv_items_draw, then the giants.
- **10 more, the last of 2026-12-24** (24 to 424 instructions): inv_items_draw, ambience_for_actor, boss57_muzzle_position, automap_floor_sync,
  player_build_input, actor_draw_pass, rwsky_light_pipeline_build_packet (387 words to 0), actor_select_lights, anim_compressed_key_interpolate and
  anim_compressed_key_add. Closer: movie_subtitle_draw_text_line 406 to 1, inv_quick_slots_draw 12 to 2, text_draw_glyph 21 to 10, special_fx_table_find 22 to 16.
  The find of the day is that a macro of the original's, `do { } while (0)`, weighs the registers' ranking: `dw.py` tries one round every run of
  statements (all functions up to 60 words off were tried once; brief.md, "look for a macro first").
  - movie_subtitle_draw_text_line (1): the left edge's variable is used for something else too, further down (any second use gives the word; none tried
    leaves the rest alone).
  - inv_quick_slots_draw (2): the first half of the slot texts' address is worked out before the first call.
  - rwsky_light_pipeline_node_setup (6): the first six stores; the orders tried are many, the cache's address comes first in the original.
  - fx_pipeline_node_render (38): written with overlay_node_render's matched text it is right but for the zero words' spare register (v0, where the
    original turns to v1), which GCC hands out in turn; nothing before it in the file matters (tried).
- **7 more, 2026-12-24** (212 to 5014 instructions): bsp_build_from_geometry, strings_table_init (C++ start-up code: the text tables' starting values;
  4549 words to 0), movie_frame_upload_and_draw, bsp_insert_polygon (forced: a `volatile` debug flag), card_list_save_dirs (410 to 0),
  card_delete_save_dir, player_serialize. The rules are at the end of the lessons in `brief.md`. Stuck, with what is known:
  - menu_view_init (6 in nearstart/, 18 in src/): start-up code as well; two registers tie (3 uses over 42 against 3 over 44) and fall the other way.
  - capture_copy_framebuffer (25): both spots hang on when the packet pointer is loaded: in the picture's own block it is loaded before the
    word is stored; before the size loops after the frame's height. It must be C (its packet macro isn't C++).
  - shadow_project_onto_world (4): two stack slots; right if `nodes_pushed` had a number from 138 on, or T were 93 or 107 (ours 87).
  - broken_door_make_panel (14 in nearstart/): no T gives the order; the actor must have a register number of 114 to 128, where a parameter has 84.
  - emitter_run_init, effect_instance_alloc (3): the original has the zero in a register of its own inside a real loop; every form of ours stores a
    constant, whose reload takes v0 and v1.
  - sound_update (3 in nearstart/), water_ripple_step (8 instructions, all about `settled`: the original keeps a 1 in s0 over the first memset, stores it, then
    `movn`s it to 0 when force_rebuild; ours folds to one `sltiu`), broken_door_dent (330: only the first arm of the rows' loop, and the registers after it),
    goal_fire (3: the plain text; one `addiu` sits elsewhere).
- **3 more, 2026-12-24, 2659 proven, 36 left to match** (19 to 1354 words): model_group_load (1354 words to 0), sound_update (363 to 0),
  spawn_copy_dead. The lessons are the last section of `brief.md`'s; the aligned comparison (`variants/dsw.py`, `dif.py`) and the random search over a
  hole in a file (`variants/rgen.py`) found the last two. Count aligned, not by position: one extra word shifts everything after it.
  - script_run_actions (2319 words): 102 of its 103 actions exact in nearstart/. One statement is left, `journal_goals[n / 16] |= 1 << ...`, the same in
    goal_fire. What GCC saw there is known (a loop that never goes round, dead branches), what was written isn't: both match with such loops
    (goal_fire.c in nearstart/), which is a trick, so neither is in src/.
  - bolt_spawn (4, or one register written plainly): matches with two dead null checks on the list's address and an address-taken local (found by the
    search), no natural text does; not kept.
  - automap_material_whiten: 10 to 2 (two float stores stand the other way round).
  - spawn_copy, actor_send_message, movie_threads_start, creature_chase_check (3 aligned: a `nop`'s place and a branch-likely): next for the search.
- **The game's real compiler, 2026-12-24:** SN Systems' build of EE GCC 2.9-ee-991111 (`991111b/r4`), not Sony's
  (`research/lead/sn-compiler.md`). It is the build's default now (`scripts/build.sh`; `RLH_CC` picks another), run by
  `compilers/wibo` when it is there. It gave, or helped to: automap_paint, goal_fire, goal_list_draw, effect_instance_alloc,
  emitter_run_init, fx_bsp_draw_back_to_front, fx_pipeline_node_render, shadow_project_onto_world, special_fx_table_find,
  **script_run_actions (2319 words)** and **creature_on_hit (1788)**; before it, actors_free_deleted, rumble_large,
  movie_threads_start and fx_im3d_queue_triangle_list. The lessons: `brief.md`, "The game's real compiler".
  - creature_on_hit needs `taken = 1;` after the sparks of a hit that took nothing: the original sets something there that
    nothing reads. Marked as a nudge in its comment.
  - Then water_ripple_step (649), pad_handle_state_change, model_create_mesh_clump, text_draw_glyph, weapon_message (1182)
    and spawn_copy: 2679 proven, 16 files left. weapon_message has one call in both arms of a test (`holder == sender` is
    inferred; the original's test can't be read back), marked as a nudge.
  - bolt_spawn matches with `bolt_pool.free = bolt_pool.free;` after the insertion, a line that changes nothing: not in src/.
  - menu_view_init is the compiler's own start-up function. Written as the menu's global objects it is 6 words off; it needs
    C++ constructors, which src/ doesn't have yet: the owner's to say.
  - **camera_track (3485 instructions, the biggest one left), weapon_lob_for_creature, broken_door_dent and
    actor_send_message: 2683 proven, 12 files left.** camera_track was written again class by class as C++ (`brief.md`: vectors in slots). Header changes: the
    model group is an enumeration (`ModelGroupId`: anim.h's `group`, actor.h's `model`), path_spline_nearest takes the tangent
    last, and camera_track.h's second names for 0x40f610 to 0x40f61c are gone.
  - The 12, and what each lacks (words, or instructions lined up): movie_subtitle_draw_text_line (1: one `or`'s operands),
    automap_material_whiten (2), creature_chase_check (2: a `nop` and a branch-likely), broken_door_make_panel (2),
    bfg_make_dart_gun (2 in nearstart/), inv_quick_slots_draw (2), bolt_spawn (4; or with a helper
    for the insert, only a0 where the original has a1), fx_mat_bridge (6), menu_view_init (6), rwsky_light_pipeline_node_setup
    (6), shadow_receivers_instance (7), capture_copy_framebuffer (24 in nearstart/: the packet cursor's load is hoisted
    before the other two values instead of after them, and two registers are swapped in the texture words' quad).
  - **2026-12-25: rwsky_light_pipeline_node_setup, inv_quick_slots_draw, bfg_make_dart_gun, fx_mat_bridge and
    capture_copy_framebuffer: 2688 proven, 7 files left.** All from reading the compiler's own scheduling listing (`brief.md`,
    "The compiler's own listing"). Header changes: `RwModuleInfo` and `im3d_module` (fx_light.h), `total_indices` in MeshHeader,
    `HitType` and `ProjectileWord01` (bfg.h), rw_sky2_raster_get_tex_words returns its raster (renderware.h).
  - **The same day, GPT-6.3 Astra (Codex) on the 7 left: movie_subtitle_draw_text_line, shadow_receivers_instance,
    broken_door_make_panel and menu_view_init: 2692 proven, 3 files left.** Its reports: `research/lead/astra/`. menu_view_init is
    in C; `astra/menu_view_init_cxx/` has it with real C++ constructors, which matches too and is likelier the original's
    form, but src/ has no such classes: the owner's to say. MenuViewState is now anim.h's AnimState (ingame_menu.h).
  - The 3, and what is known:
    - automap_material_whiten (2): matches only with `volatile` on the surface and on the alpha read (nearstart/, with why).
      Astra found no other way either and would keep the plain C.
    - bolt_spawn (4; or, written plainly, only the pool's address in a0 for a1): one more value lives in a0 and leaves no code.
      Only a pool pointer written back to itself does it. 420 more insert forms by Astra: nothing; it would keep the plain C.
    - creature_chase_check (2): v0 must count as read at the start of both "give up" blocks. A forced file proves that this
      alone is enough (`astra/creature_chase_check_forced.c`: two empty asm reads, not for src/). What read it is open. A second
      test there with the same statements in both arms isn't it (`variants/try_cc50.py`, 1,984 forms).
  - What is left is in `research/status.md`; the closest attempts are in `research/lead/nearstart/`.
- **The owner's decisions, 2026-12-23:** a function that matches only as C++ may be built so (`BUILT_AS_CXX`,
  `include/rlh.h`). The `volatile` buffer in `maths.h`'s inline VU0 helpers counts as plain C, since the evidence beside
  it says it was written: put to the owner, who didn't object.
- **The owner's decision, 2026-12-25:** automap_material_whiten and bolt_spawn stay plain C that is slightly off (2 and 4
  words). The versions that match need a trick (`volatile`, a line that does nothing) and stay in the notes.
- **Hidden functions with no C yet: none (2026-12-25).** pad_state_snapshot_copy, spline_load_looped, spline_load_open,
  card_base_list_save_dirs and two routines of two instructions are written and match (`research/hidden-functions.md`).
  `scripts/uncovered.py` checks every word of the game's code for a routine without C.
- **The half-named struct fields: done (2026-12-25, the owner's "do all").** Names like `word_32` went from 323 to 64, gaps
  like `unknown_1c` from 991 to 578 (228 more are marked `pad_XX`: nothing in them). What is left has a note saying what is
  known; most of it no code uses. Names that were wrong are corrected: the left and right stick were swapped
  (`pad_input.h`, `PadPortWide`), `Creature.link` is its AI record (`AiRecord`; `CreatureLink` is gone), `screen05_toggle` is
  `subtitles_on`, `BLEND_FUNCTION` is `GS_TEX1_FILTER`, `shell_kind` is `projectile_type`, `ActiveSound` is 24 bytes.
  Conventions: `include/rlh.h`, top. Scripts: `research/lead/naming/`. Function names stay the export's.
- **The compiler tricks: 34 down to 18 (2026-12-25), with none lost.** 16 match in plain C, or with a variable's own true type.
  How, and what the compiler does: `research/lead/cleanup/README.md`.
- **Then 18 down to 1 (2026-12-26): a ruling, not new matches.** The 18 each kept one `volatile`; the owner had GPT-6.3 Astra
  rule on them (`research/lead/astra/volatile_ruling.md`). 17 count as plain C, since the original's programmers probably wrote
  it: seven through `PacketQuad`'s volatile words in `packet.h` (one declaration where there were three ways), ten by name in
  `status.py`'s `RULED_ORIGINAL`. `translucent_draw_section` stays forced: too little to tell by.
- **Tidied the same day, every file's code unchanged:** about 600 copies of small vector helpers are one each in `maths.h`
  (`attach.h`, `body.h`), 60 of `PaddedVec` too; 11 files' own VU0 distance, which wrote past the end of a variable, is
  `maths.h`'s; 12 variables with two or three names have one (`next_serial`, `text_clip`, `pad_sticks` ...); comments about
  pins and tricks that are gone are rewritten. Left: 41 lesser helpers in two to five files, 32 small structures written more than once,
  about 200 "nudge" notes (each tried: the code needs them).
- **The whole game builds from `src/` (2026-12-26, the owner's "ok build it"): the file is the disc's, SHA-1 and all.**
  `scripts/build_game.py` (5 s; tests: `scripts/tests/test_build_game.py`). 954,904 of the game's 964,424 bytes of code are
  ours, with 18,213 bytes of strings, constants and jump tables. From the disc: the libraries, the VU microcode, the game's
  variables and tables, crt0's `entry`, the three unmatched functions, and between functions 1,595 alignment words and 302
  dead ones (checked: nothing jumps to, points at or runs into them). `--ours` takes our C for the three as well: 11 words off.
  `scripts/run_game.py` boots that one in PCSX2 from power-on to Nick walking in the first level; the three functions
  themselves (map, bolts, chasing creatures) weren't reached there. Where our strings and tables go:
  `research/game-layout.tsv` (`--layout` makes it again when a file's own strings change).
- **It found one wrong function the checker had passed:** loading_image had four wrong state numbers (26, 33, 40, 47 for
  25, 35, 43, 49). match_check.py compared only a jump table's first entry; it compares them all now. The port had them right.
- Next, if wanted: the game's variables and tables written out in C, as the two Nicktoons decomps have; the build would
  check each.
- **`build/` was deleted, with the lead's notes in it.** They are recovered from think's older copy and live in
  `research/lead/` now, in git (its `README.md` says what was not recovered). `build/` on pi was refilled with what
  think had; `build/pads/` and `build/permuter/` are gone (the pads are made again when needed).
