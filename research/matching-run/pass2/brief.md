# The matching run's second pass: the helpers' brief (2026-11-09)

The first pass wrote C for 1144 game functions that the savestate replays never reach; 851 compile to the
original's exact instructions. Your functions are among the 293 that don't yet: each is already in `src/`, written
and close to the original, with what still differs on its first line. **Your job: change the C until
`scripts/match_check.py` says MATCH, or at least until fewer words differ.** A strict script judges the result
(`research/matching-run/gate.py`), so only real progress counts.

## Before you start

- Working directory `/root/projects/rlh-decomp`. Environment for every command:
  `export RLH_DATA="/root/projects/RLH PS2/RLH - Run Like Hell (USA)" RLH_PORT=/root/projects/run_like_hell_bevy`
- Read `AGENTS.md` (the rules), then `research/matching-run/brief.md` (the first pass's brief: its sections
  "Declarations" and "What the trial and earlier runs learned" apply to you; where it differs from this page,
  this page wins), and the "Compiler rules learned" in `research/matching-trial/README.md`.
- Your batch: the rows of `research/matching-run/pass2/work.tsv` whose first column is your batch number. The
  `batch` column is the first pass's batch: read that batch's notes for your function in
  `research/matching-run/results/BB.md` (what was tried, what the helper thought was left).
- Make a scratch directory `build/pass2/NNN/` (NNN = your batch) and keep every scratch file there. **Never
  write files anywhere else** (not `/`, not `/tmp`, not the port's checkout).
- Save each function's file before you change it: `cp src/NAME.c build/pass2/NNN/NAME.c.orig`.

## Each function

1. `python3 scripts/match_check.py --show src/NAME.c`: the instruction-by-instruction diff (`!` marks a
   differing word). `python3 scripts/fn.py NAME`: the original's disassembly with calls and globals named.
2. Work out why the compiler's output differs, change the C, run match_check again. Repeat. Typical causes:
   the order of statements or of declarations, a temporary variable kept or removed, a test written another
   way (`!=` vs `==`, a `goto`, a `do ... while`), a value kept in a variable instead of reloaded, signed vs
   unsigned, a cast, a loop's shape, an `if`/`else` arm's order. Change one thing at a time; keep what helps.
3. Up to **40 match_check runs per function** (scratch builds don't count). Stop at MATCH, or at 40.
4. Keep the best version (fewest differing words) as `src/NAME.c`. **If you ended no better than you started,
   put the saved file back exactly** (`cp build/pass2/NNN/NAME.c.orig src/NAME.c`).
5. The code must stay a correct reading of what the function does, and must build (never BROKEN).

## What earlier batches of this pass learned (check these first)

- **A callee's prototype.** When a call's argument moves come out in another order, or the register a value lands
  in after a call differs, the callee's declaration is often the cause: a float parameter declared in the wrong
  place (EABI gives floats f12... and ints a0... whatever the order, but the order of the argument moves shows it:
  `actor_play_sound`, `text_layout`, `shield_effect_attach` were all declared wrong), or a `void` that returns a value
  (or the reverse). Try the fix in a header copy with `RLH_INCLUDE` and propose it.
- **A record's field offset in a second `addiu`** (`lui`/`addiu base`, then `addiu field`) comes only from a struct
  member access; a symbol plus a constant folds into one `%lo`. Look for a record type in `include/` (e.g.
  `MatanimRecord`).
- **An array member, not a scalar field's address,** gives the original's index shape for an inner loop over a
  group's fields.
- **Store order:** this compiler often emits the last of a run of independent stores first; try the permutations.
- **A counter on the struct field** (`s->n++` after storing 0) keeps the original's register copy; a local counter
  folds into one induction variable.
- **Shared exits:** GCC 2.9 has no cross-jumping, so a block two branches share must be one `goto`/label in the source.
- **The card retry loop:** `tries--; if (status >= 0) break; ... } while (tries != 0);` (card_mkdir).
- **Pinning a register** (`register int x asm("$2");` in a small block, which writes no instruction) is allowed
  when nothing else gives the original's register; say why in the file's comment.
- **A parameter the callee never reads** still shows in the caller: if the original sets an argument register the
  prototype doesn't have (`actor_speed_scale_add`'s a1, round 4), propose the parameter.
- **A global's element type decides its address form:** an `int[]` index builds the whole address once (`lui` +
  `addiu`, then `lw 36(reg)`); a cast on a `char[]` gives the `%hi` in a register, `%lo` in the load. A global
  reached gp-relative in one place and from a built address in another may be the file's own: try `OWN(...)`.
- **One value in two C variables** (a loop bound and a later count) can move the register allocation to the
  original's even when the loop is the same.
- **A store in a call's delay slot** in the original is a statement before the call in the C: this compiler
  never moves a store across a call.
- **A loop the original did not invert** (an entry jump to a test at the top) comes only from an explicit `goto`.
- **A local for a pointer both `if` arms use** lets GCC hoist its load into a plain branch's delay slot.
- **A count-down loop whose -1 the original loads inside the loop** (the `*_statics_init` family's later loops) is a
  `goto` loop: `n = 127; next: n--; if (n != -1) goto next;` (no loop notes, so loop.c leaves the -1 in; three of the
  family match so). A `for` there hoists the -1. An outer loop that is 8-byte aligned (a nop before its label) but
  keeps its -1 inside is still open (`grid_cell_init`).
- **A `switch` of five or more labels is a jump table** here; where the original has a compare tree with the bodies
  out of line, write nested `if`s that `goto` labelled bodies, in the original's order (`pad_wait_state_settled`).
- **A load the original keeps in its own branch arm** (not hoisted, not in a delay slot): a volatile view of it, e.g.
  `*(volatile unsigned char *)&g` when only the byte is stored (`missile_lock_lamps`); a value the original reloads
  after a store: `asm volatile("" : "+m"(x));` after the store (`screen04_input`). Say why in the file's comment.
- **Copies of a record's parts** often go in destination-address order (`shadow_pipeline_create`).
- **A pointer local declared inside the loop body** gives the original's per-pass copy and reload
  (`effects_init_pools`).
- **A void function whose last statement is a call** becomes a sibling call (`j X`) here; where the original has
  `jal X` then `jr ra`, an `asm volatile("" ::: "memory");` after the call keeps it (`movie_alloc_buffers`). But
  first check that the original doesn't return a value (`inv_combine_accept` returned int).
- **`-dg` shows the register allocator's choices:** `scripts/cc.sh ee-gcc2.9-991111 "-O2 -G8 -dg" X.i out.o` writes
  `X.i.greg` (each pseudo's refs, live length, priority and the register it got). `scripts/cmp.py ELF OBJ SYMBOL
  ADDR --show` is match_check's compare without a counted run.
- **A `do { } while (0)` around a block** makes GCC 8-align the label after it (a nop): write the block out plainly.
- **Arm order of an `if`/`else`** decides the block layout and the branch-likely choice: try both (`rw_file_seek`).
- **`for (;;) { ...; if (a || b) break; }`** keeps both tests at the bottom where `do ... while (x && y)` splits them.
- **A run of stores the original schedules in some order:** write them in that order (`menu_view_init` 112 to 67).
- **`card_get()`'s result** lands in the original's v1 with a `$3` pin (`card_startup_check`, `screen62_input`).
- **The original's register allocation hangs on GCC's priority** `floor_log2(refs) * refs / live_length` (`-dg`): a
  near tie flips with one more or fewer use or a shorter live range (`ammo_steer_to_target`).
- **A loop over records whose fields the original reaches at -8, -4, 0** steps a pointer to the record's last used
  field, not its start (`ingame_menu_goals_tab_draw`; the other tab draws likely share it).
- **A struct copied through one temporary** (`a = tmp = b`) gives the original's `ldl`/`ldr` copies through the stack
  (`collision_player_probe`); a matrix row read as `m->at.x` plus `&m->at` gives `lwc1 32(v0)`, `addiu v0,v0,32`.
- **A global the file declares `OWN` but the original reaches absolute** (gp-relative only in a delay slot) is
  another file's: propose an `AT` for it in a header (`automap_tri_box`).
- **A constant the original keeps in a saved register from the prologue** is a named local (`int lit = 255;`,
  `screen41_draw`); a byte store of -1 is `signed char` (`addiu v1,zero,-1`), of 255 `unsigned char`.
- **Dead locals and dead stores the original has** (a frame's unused `RwV3d`s, a store never read) keep its frame size
  and slots: keep them (`debug_draw_sphere`, `movie_frame_upload_and_draw`).
- **A branch from one case into another case's body** is a missing `break` in the original: check the target.
- **A `memcpy` of a constant size is inlined** (as `ldl`/`ldr` words); the original's call needs the size in a named
  local (`mpps_load`, `movie_subtitle_font_load`).
- **Runs of stores in an initialiser** may need the reverse of the original's order: the scheduler can emit blocks back
  to front (`footprint_add`); try both.
- **match_check counts the original's words that ours never reaches**; `cmp.py`'s "differ in place" is not the score.

## The rules (the gate fails your batch on any of these)

- **Edit only your batch's `src/` files and your results file.** Never edit anything in `include/`, `scripts/`
  or elsewhere, and never create or delete files in `src/`. Other helpers work in this checkout at the same time.
- **No git command that changes anything** (no commit, add, stash, checkout, reset, restore). `git diff` and
  `git log` are fine.
- **No declarations in `.c` files**: no `extern`, no function prototypes. Every declaration lives once in
  `include/`. (`OWN(...)` for the file's own gp-relative data is allowed, as `include/rlh.h` says, and `static`
  helpers.)
- **Never write Ghidra's names** (`FUN_...`, `DAT_...`, `LAB_...`, `PTR_...`) in code or comments.
- **Never `"+r"` in inline asm.** Never paste the original's instructions as inline asm to force a match.
- Never touch `../run_like_hell_bevy` (reading its `docs/research/function-notes.tsv` is fine) or any savestate.

## When a header is the problem

Often the only thing left is a declaration: a prototype that returns `void` where the original returns a value
(look for `v0` set before `jr ra`), a missing or extra parameter, a global declared `AT` where it should be
`AT_ABS` (or the reverse), a struct field's type. You can't edit `include/`, but you can **try** the change:

    mkdir -p build/pass2/NNN/inc && cp include/HEADER.h build/pass2/NNN/inc/
    # change the declaration in build/pass2/NNN/inc/HEADER.h
    RLH_INCLUDE=$PWD/build/pass2/NNN/inc python3 scripts/match_check.py src/NAME.c

(`RLH_INCLUDE` is searched before `include/`. If the change seems to have no effect, another header includes
the original: copy that one into the same directory too.) If it matches, or gets closer, write the exact
change under "Header changes for the lead" in your results file, with the result it gave. Keep `src/NAME.c`
building against the real headers.

## The first line of each file

The first line states the verdict, after `NAME 0xADDRESS: `, and the gate checks it against match_check:
- MATCH: `byte for byte the original's (match_check.py: MATCH, 2026-11-09).` and then the rest of the comment.
- Not yet: `UNCHECKED (match_check.py: NO MATCH, N words differ, ours X words, original Y; WHAT STILL DIFFERS).`
  N must be match_check's number for the file as you leave it.

Keep the rest of the comment true: if what the function does is unchanged, leave it; never write "verified"
for something you didn't check against the disassembly.

## Before you reply

1. `python3 research/matching-run/gate.py self src/A.c src/B.c ...` (your files): it must say `self check: OK`.
2. Write `research/matching-run/pass2/results/NNN.md`:

       # Matching pass 2, batch NNN

       | function | before | after | runs | what made the difference, or what is left |
       |---|---|---|---|---|
       | NAME | NO MATCH 12 | MATCH | 9 | ... |

       ## Header changes for the lead
       (each: the header, the exact old and new line, and what match_check said with it; or "none")

       ## Lessons
       (a compiler behaviour you learned that would help on other functions; or "none")

3. Your final reply, at most 10 lines: each function's before and after, and any header change you propose.
