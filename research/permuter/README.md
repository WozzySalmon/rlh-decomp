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
- `target.o`: the original's words for the function, as an object (`.word`s; it has no relocations).
- `compile.sh`: the match build of an already preprocessed file: `cc1 -O2 -G8`, then the game's assembler,
  `ps2eeas`, under Wine. `permute.py` keeps a Wine server running (`wineserver -p`), which makes an assemble
  0.08 s instead of 0.8 s; on 20 threads the permuter makes about 110 tries a second.
- `settings.toml`: the function, `compiler_type = "gcc"`, and objdump for the R5900 (`-m mips:5900`).

## The verdict is match_check's, not the permuter's score

The permuter scores a try by comparing objdump's text with the target's: 5 a differing field, 60 a reordered
instruction, 100 one too many or too few. The target has no relocations, so where ours names a symbol (a call, a
global) the field always differs: the same few points in every try. That moves no try past another, but the score
never reaches 0, so the permuter can't say "matched".

`permute.py judge NAME` says it: it builds the permuter's best-scoring tries (`output-SCORE-N/source.c`) with
`compile.sh` and counts the words that differ from the original's with `match_check.py`'s own compare. Checked:
for `base.c` it gives the count on the file's first line (`scripts/tests/test_permute.py`).

A try is not a file for `src/`: it is the preprocessed file, one function, in the permuter's formatting, its
comments gone. It shows which change makes the code match. **The change is then made in `src/NAME.c` by hand** (or
by a helper given the try), `scripts/verdict.py` sets the first line, and `gate.py check` judges it like any other
change. The permuter's changes are often odd (a temporary nobody would write): keep the code a correct, readable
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
- **None is in `src/` yet.** "Every word matching" is the judge's count on the try (relocated fields masked, as
  `match_check.py` compares words); the addresses are checked when the change is in the src file and
  `match_check.py` runs on it. A try often stacks changes that don't matter on the one that does
  (`automap_free_room_buffers`: seven new variables): find the one, write it plainly.
- **Open: files with `static __inline__` helpers.** `strip_other_fns.py` cuts the helpers' bodies, so they aren't
  inlined and `base.c` isn't the file's code: `screen59_input` (8 words by `match_check.py`, 55 by the judge),
  `game_init` (12, 82) and `bfg_fire_dart` (10, 123) were searched from the wrong start and found nothing. Keep
  inline helpers in `base.c`, then run those three again. For every other row the judge's count before the run
  is `match_check.py`'s.
- Not run: the 131 functions more than 20 words off.
