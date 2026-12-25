# decomp-permuter on the functions that don't match (from 2026-11-10)

The owner's yes (2026-11-10) to trying `decomp-permuter` on the UNCHECKED functions of the matching run
(`../matching-run/README.md`): the second pass's last rounds matched 2 of 60, and what is left is register choice
and the order of instructions, which is what the permuter is for. It changes the C at random (a temporary for an
expression, two statements swapped, a type changed ...), compiles each try, and keeps the tries whose instructions
come closer to the original's. It needs no helper and no subscription: only pi's processor.

`permute.py` (its docstring has every command) sets a function up for the permuter, runs it for a time, and judges
what it found.

## Setup

- The permuter: `git clone https://github.com/simonlindholm/decomp-permuter` (pi: `/root/tools/decomp-permuter`; the
  `PERMUTER` environment variable names another place), and in it a Python environment with its two packages:
  `uv venv .venv && uv pip install --python .venv/bin/python toml Levenshtein`. Tried at its commit `860b6d9`.
- The compilers and Wine, as for the match build (`../../README.md`, "Setup"), and `RLH_DATA`, `RLH_PORT`.

## How it is set up for this game

`permute.py setup NAME` makes `build/permuter/NAME/` (not committed):

- `base.c`: `src/NAME.c` through the release's own `cpp`, the match build's way (`-DMATCH_BUILD`: globals in the
  game's form), with every other function of the file cut down to its declaration (the permuter's
  `strip_other_fns.py`).
- `target.o`: the original's words for the function, as an object (`.word`s), with `base.c`'s relocations at the
  instructions that line up with ours (2026-11-21, `target_relocations`), so the permuter's score can reach 0. The
  range is `match_check.py`'s: a function's jump-table cases included, up to the first `AT_FN` function inside it;
  an `AT_FN` function (a callback in another's export range) can be set up by its own name, and `list`/`batch`
  name it when the words that differ are its.
- **Since 2026-12-24** every build here is SN Systems' compiler (`research/lead/sn-compiler.md`), and with `compilers/wibo`
  the search assembles with `ps2eeas` itself (3 ms): the two fast ways below are only for a machine without it.
- `compile-sn.sh`: the match build of an already preprocessed file: `cc1 -O2 -G8`, then the game's assembler,
  `ps2eeas`, under Wine. `permute.py` keeps a Wine server running (`wineserver -p`), which makes an assemble
  0.08 s instead of 0.8 s. Every verdict (`judge`) is this script's.
- `compile-fast.sh` (2026-11-13): the same `cc1`, then `sn_like.pl` and the native GNU assembler of
  `ee-gcc2.9-991111`, 2 ms instead of 85. `sn_like.pl` rewrites the compiler's output into the forms `ps2eeas`
  gives: another file's small global not gp-relative (the compiler writes the `.extern` lines after the code, and
  `ps2eeas` is one-pass), except in a branch's delay slot, and `li.s` as `lui`/`ori`/`mtc1`.
- `compile-fast01.sh` (2026-11-21): the same with the GNU assembler of `ee-gcc2.9-991111-01`, which leaves out the
  nop after an `mtc1` to a partner register as `ps2eeas` does, but differs from it elsewhere. Of the 122 functions
  within 20 words of a match: 91 agree with `compile-fast.sh`, 6 more with this one, 25 with neither.
- `compile.sh`, the permuter's: a copy of the first of `compile-fast.sh`, `compile-fast01.sh` that gives
  `compile-sn.sh`'s words for `base.c` (relocated fields masked), else of `compile-sn.sh`; the file `assembler`
  says which (`fast`, `fast01`, `sn`), and so does
  the row's `assembler` column. Fast on 153 of the 162 functions within 20 words of a match, 550 of all 804 that
  don't match (2026-11-13); what it doesn't copy is the nop `ps2eeas` leaves out after an `mtc1` to a partner
  register, and `li.d`/`dli`. The permuter makes about 360 tries a second on 20 threads with it, 105 without
  (the rest of a try is now the compiler's 7 ms and the permuter's own 8 ms).
- Compiles keep their files in `/dev/shm/rlh-permute-NAME/`, which `run` removes at the end (the permuter is
  killed, and the compiles it was in the middle of leave theirs).
- `settings.toml`: the function, `compiler_type = "gcc"`, and objdump for the R5900 (`-m mips:5900`).

## The verdict is match_check's, not the permuter's score

The permuter scores a try by comparing objdump's text with the target's: 5 a differing field, 60 a reordered
instruction, 100 one too many or too few. Until 2026-11-21 the target had no relocations, so where ours names a
symbol (a call, a global) the field always differed and the score never reached 0. Now `target.o` carries
`base.c`'s relocations where the instructions line up: a function that matches scores 0 (`hud_health_draw`: 95
before), and `run` passes `--stop-on-zero`, so a run that finds the original's words ends there. The symbols in
`target.o` are `base.c`'s, so a score of 0 is still only the permuter's word. Example (2026-11-22): its `game_init`
try swaps two calls with no arguments; the words match (a call's target is a relocated field), the call addresses
don't, and match_check says WRONG ADDRESS.

`permute.py judge NAME` says it: it builds the permuter's best-scoring tries (`output-SCORE-N/source.c`) with
`compile.sh` and counts the words that differ from the original's with `match_check.py`'s own compare. Checked:
for `base.c` it gives the count on the file's first line (`scripts/tests/test_permute.py`).

A try is not a file for `src/`: it is the preprocessed file, one function, in the permuter's formatting, its
comments gone. It shows which change makes the code match, among others that do nothing:
`python3 research/permuter/minimise.py NAME` drops every change the match doesn't need and prints what is left as a
diff. **That change is then made in `src/NAME.c` by hand** (or by a helper given the diff), `scripts/verdict.py`
sets the first line, and `gate.py check` judges it like any other change. The permuter's changes are often odd (a temporary nobody would write): keep the code a correct, readable
reading of the function, and say in the file's comment what the odd part is for, as the brief asks of a pin.

## Running it

    python3 research/permuter/permute.py list                    # the UNCHECKED functions, fewest words first
    python3 research/permuter/permute.py run NAME --seconds 300  # one function
    python3 research/permuter/permute.py batch --seconds 60 --within 20   # the near ones with no row yet
    python3 research/permuter/permute.py report                  # what matched, what came closer

**Time is the number of functions times the seconds each gets**: the permuter never finishes a function, it
searches until it is stopped. The first batch (2026-11-10) gave all 215 functions 300 s, 19 hours, and the owner
stopped it: the permuter is for near misses, and a function hundreds of words off is unlikely to move. So: a short
pass over the near ones (`--within 20`, 60 s each), then a longer run of the ones that came closer.

A batch in the background, on 20 of pi's 24 threads, stopped with `kill $(cat build/permuter/batch.pid)` (it takes
the permuter with it; the function it is on is lost, the rows before it are kept; `batch` goes on from there):

    nohup nice -n 10 python3 research/permuter/permute.py batch --seconds 60 --within 20 -j 20 \
        > build/permuter/batch.log 2>&1 & echo $! > build/permuter/batch.pid

Rows are in `build/permuter/results.tsv`: the words differing before and at best, the permuter's score of
`base.c` and of the best try, the tries made, and the best try's directory.

## The first runs (2026-11-10)

- All 215 at 300 s each was 19 hours; the owner stopped it after two functions (one matched).
- **The 84 within 20 words, 60 s each (two of them 300 s), 93 minutes of pi, 587,000 tries: 23 have every word
  matching, 20 came closer, 41 no closer.** `results.tsv` has the rows; `tries/NAME.c` has each of the 43 tries that
  came closer, its function alone (`permute.py keep`: `build/` is not committed, and `setup` clears a function's
  tries when it is run again).
- The 23: `anim_frames_pose_to_keys`, `automap_free_room_buffers`, `capture_create`, `card_read_file`,
  `crt_run_global_ctors`, `footprint_set_quad`, `grid_cell_init`, `inventory_clear`, `inventory_relink`,
  `memcard_string_to_sjis`, `movie_restore_scratchpad`, `movie_save_scratchpad`, `npc_muzzle_position`,
  `npc_state_keep_away`, `pad_open_port`, `particle_burst_set_colour`, `particle_pipeline_create`,
  `scratchpad_restore_from_ram`, `scratchpad_save_to_ram`, `scriptent_make_room_under_cap`, `spawner_update`,
  `sway_build_spline`, `wave_pool_init`.
- **All 23 are in `src/` and MATCH** (the owner's "do the fix and then submit the 23", 2026-11-10): every word
  and every address, `gate.py check` passed (1311 of 1503 match), one commit a function. How: `minimise.py`
  cut each try down to the changes the match needs (one to four; `automap_free_room_buffers` eleven), and those
  were written into the src file by hand, each with a comment saying what it is for. 22 matched as first
  written; `inventory_relink` needed the try's exact form (`(&model_records[i])->clump`, not
  `model_records[i].clump`).
- What the 23 were:
  - **A declaration**, six: `FlushCache` returns nothing (`scratchpad.h`; Sony's own prototype), which alone
    matched the four scratchpad copies; `memcard_string_to_sjis` is void (and still returns a value);
    `spawner_update` calls `actor_spawn_from_record` as a function that returns something.
  - **An empty or wrapping `do { } while (0)`**, seven: `anim_frames_pose_to_keys`, `capture_create`,
    `grid_cell_init` (the 8-byte alignment the brief had open), `npc_state_keep_away`, `npc_muzzle_position`,
    `crt_run_global_ctors`, `footprint_set_quad`. A macro's leftover in the original, presumably.
  - **A value through a local**, eight: `inventory_clear`, `card_read_file`, `pad_open_port`, `sway_build_spline`,
    `wave_pool_init`, `automap_free_room_buffers`, `inventory_relink` (the other way: without the local),
    `scriptent_make_room_under_cap` (a `char` flag, and no `return 0`: the original falls off the end).
  - **An order or a test's form**, two: `particle_pipeline_create` (two copies swapped),
    `particle_burst_set_colour` (the counter cleared inside the test).
- **Files with inline helpers** (their own `static __inline__`, or a header's) were searched from the wrong
  start: the permuter's `strip_other_fns.py` cut the helpers' bodies, so `base.c` wasn't the file's code
  (`screen59_input`: 8 words by `match_check.py`, 55 by the judge). Fixed (`one_function` keeps an inline function
  whole); the three it touched, run again for 60 s: `screen59_input` no closer, `game_init` 12 to 8, `bfg_fire_dart`
  10 to 9. For every other row the judge's count before the run was `match_check.py`'s.
- Left: the 20 that came closer and the 41 that didn't (`tries/` has the closer ones' tries, uncut: `minimise.py`
  is for a try with no word differing), and the 131 functions more than 20 words off, not run. A longer run of
  the ones that moved is the next thing to try.
