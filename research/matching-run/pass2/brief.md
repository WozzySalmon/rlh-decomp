# The matching run's second pass: the helpers' brief (2026-11-09)

Of the 1150 game functions the savestate replays never reach, 935 now compile to the original's exact instructions
(851 after the first pass). Your functions are among the 215 that don't yet: each is already in `src/`, written and
close to the original, with what still differs on its first line. **Your job: change the C until
`scripts/match_check.py` says MATCH, or at least until fewer words differ.** A strict script judges the result
(`research/matching-run/gate.py`), so only real progress counts.

## Batches 163 and up: the forced matches that lost their tricks (2026-11-20)

Each function in these batches **matched before 2026-11-20 only with a compiler trick**: a register pin
(`register ... asm("$n")`), an empty or move-only `asm`, or a `volatile` local or cast. The owner's rule of
2026-11-19 (`AGENTS.md`, "Forced matches") took the tricks out, so each now differs only where a trick used to
steer the compiler. **Your job is to find plain C that matches without any of those tricks.** A file with a pin,
an empty asm or a volatile doesn't count, even if it matches (`scripts/status.py`'s `forced()` decides).

- **The forced version is in git:** `git log --format=%h -1 --grep="was a forced match" -- src/NAME.c` names the
  commit that took the tricks out; `git show THAT^:src/NAME.c` is the forced match. Its pins name exactly which
  variable needed which register, and its comments say why. Start there.
- **Two plain-C causes found on 2026-11-20 (try these first):**
  - A float that GCC gives `$f0` where the original has `$f1`: the global allocator takes the first free
    register unless the variable has a copy preference. Giving the variable a start value it never uses
    (`float x = 0.0f;`) ties it to the zero constant's register when one is nearby, which matched
    `bfg_fire_shot` and `bfg_fire_missile`. More generally: two variables merged into one (one `int tmp` used
    for two values) share one register, which matched `creature_flee_or_hold`.
  - A VU0 block stored through a register pointer where ours stores sp-relative: the block is a `u_long128`
    local (`include/maths.h`) filled through `float *p = (float *)&va;` (a `float[4]` array always folds onto
    sp), and the VU0 asm leaves `"$2"` out of its clobbers so the pointer can take v0. This matched 13 files
    (`npc_distance_at_least` is the model).
- Read the `.greg` dump to see why a variable got its register: `CFLAGS_EXTRA=-da` is not wired up, so run the
  compiler by hand as `scripts/build.sh` does (its `cpp` line, then `cc1 -quiet -O2 -G8 -da FILE.i`), and read
  the "conflicts:" and "preferences:" lines for the pseudo.
- **Never write a value through a pointer of another type to move a store** (`*(int *)&v.z = 0;` for a float):
  GCC then treats the store and the float loads as unable to alias, and may load the value before it is stored,
  so the function reads a stack leftover (batch 163's npc_take_item did this; the lead reverted it). After any
  such change, check in `--show` that every load of that variable comes after its store.
- **The lead does not take these either (2026-11-20):** a local or a call's arguments put in a stack struct, or
  reached through a pointer to them, only so GCC keeps them in memory (it works as a `volatile` would); an
  if/else rewritten as a web of gotos for a few words; a chained assignment to a variable nothing reads
  (`x = m = y;`); a variable given a wider or narrower type than its value needs (a `double` for a float, an
  `int` for a `short`) only to steer registers; a value stored back where it was just read. If your best is
  worse than the file's start, leave the file as it was.
- **A VU0 asm's block addresses must be the blocks themselves** (`(float *)&va`, `(float *)&vb`). Batch 211's
  actor_find_target passed `pa + 4` for the second block; the replays then crashed in about 30 cases. A field
  rewritten as a cast and an offset must load the same addresses as the original (`--show`): batch 227 read a
  pointer field as an embedded struct.
- Batches 163-183 hold functions the replays never reach. **From batch 184 the functions are reached by the
  replays**: a MATCH is proven on every path as before, and a file you bring closer is kept only if the lead's
  replay check (`swap_check.py`) finds it the same, so never change what it does, not even on a path that looks
  unused. Either way, a file you bring closer but don't match is kept (as in the rest of this pass) only as long
  as it does exactly what it did.

## Batches 119 and up: the last 128 (2026-11-16)

These batches hold the 128 functions the replays never reach that still don't match, after the first pass, this
pass's batches 001-118 and a permuter run. Every one has been tried at least twice, so the easy causes are gone.
Before your first run on a function, read what the earlier helpers found: `grep -n NAME
research/matching-run/pass2/results/*.md research/matching-run/results/*.md` (what was tried, what was left).
Don't repeat a change they say didn't help. Look first at the causes they didn't try, and at a declaration
(below, "When a header is the problem"): a wrong prototype or field type is the most common cause of a few words
that won't go. The run limits are the same as above.

## Before you start

- Working directory: **your own tree**, the path your task names (`/root/projects/rlh/rlh-decomp/build/trees/NNN`;
  the lead made it with `gate.py tree NNN`). It is a whole checkout that only you work in, and every path on
  this page is inside it. Never change anything in `/root/projects/rlh/rlh-decomp` itself. (A task that names no
  tree: work in `/root/projects/rlh/rlh-decomp`, where other helpers work at the same time.) Environment for every
  command:
  `export RLH_DATA="/root/projects/rlh/RLH PS2/RLH - Run Like Hell (USA)" RLH_PORT=/root/projects/rlh/run_like_hell_bevy`
- Read `AGENTS.md` (the rules), then `research/matching-run/brief.md` (the first pass's brief: its sections
  "Declarations" and "What the trial and earlier runs learned" apply to you; where it differs from this page,
  this page wins), and the "Compiler rules learned" in `research/matching-trial/README.md`.
- Your batch: `python3 research/matching-run/gate.py batch NNN` lists its functions as they are now; skip any it
  says already match. `research/matching-run/pass2/work.tsv` has the same rows; its `batch` column is the first
  pass's batch: read that batch's notes for your function in `research/matching-run/results/BB.md` (what was
  tried, what the helper thought was left).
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
3. **The run limit depends on how far off the function starts** (match_check runs; scratch builds don't count;
   2026-11-13): 60 words or fewer differ, up to **40**; over 60, up to **15**, or 40 in all if it gets to 60 or
   fewer in those. A function stopped at 15 goes in your results' "Far off" section: the lead groups these, and
   when several share one cause, one helper studies that cause across all of them.
4. Keep the best version (fewest differing words) as `src/NAME.c`. **If you ended no better than you started,
   put the saved file back exactly** (`cp build/pass2/NNN/NAME.c.orig src/NAME.c`).
5. The code must stay a correct reading of what the function does, and must build (never BROKEN).

## What earlier batches of this pass learned (check these first)

**A declaration is often the cause** (try it in a header copy, below, and propose it):
- The order of a call's argument moves shows the callee's parameter order: EABI gives floats f12... and ints
  a0... whatever the order, so a float parameter declared in the wrong place still builds (`actor_play_sound`,
  `text_layout`, `shield_effect_attach` were declared wrong).
- `v0` set before `jr ra` means the function returns a value; a register the caller uses after a call shows the
  callee's return. A parameter the callee never reads still shows in its callers: an argument register the
  original sets that the prototype lacks (`actor_speed_scale_add`'s a1) is a missing parameter.
- A global's element type decides its address form: an `int[]` index builds the whole address once (`lui` +
  `addiu`, then `lw 36(reg)`); a cast on a `char[]` gives `%hi` in a register and `%lo` in the load.
- A global reached gp-relative in one place and from a built address in another may be the file's own: try
  `OWN(...)`. One the file declares `OWN` but the original reaches gp-relative only in delay slots is another
  file's: propose an `AT` for it (`automap_tri_box`).

**Records and pointers:**
- A field offset in a second `addiu` (`lui`/`addiu base`, then `addiu field`) comes only from a struct member
  access (a symbol plus a constant folds into one `%lo`): look for the record type in `include/`
  (`MatanimRecord`). An array member, not a scalar field's address, gives the original's index shape for an inner
  loop over a group's fields.
- A loop whose record fields the original reaches at -8, -4, 0 steps a pointer to the last field used, not the
  record's start (`ingame_menu_goals_tab_draw`).
- A struct copied through one temporary (`a = tmp = b`) gives `ldl`/`ldr` copies through the stack
  (`collision_player_probe`); `m->at.x` plus `&m->at` gives `lwc1 32(v0)`, `addiu v0,v0,32`. Copies of a record's
  parts often go in destination-address order (`shadow_pipeline_create`).
- A `memcpy` of a constant size is inlined (`ldl`/`ldr` words); the original's call needs the size in a named local
  (`mpps_load`, `movie_subtitle_font_load`).

**Loops:**
- A loop the original didn't invert (an entry jump to a test at the top) comes only from an explicit `goto`.
- A count-down loop whose -1 the original loads inside the loop (the `*_statics_init` family) is a `goto` loop:
  `n = 127; next: n--; if (n != -1) goto next;` (no loop notes, so the -1 stays in; a `for` hoists it). Still open:
  an 8-byte-aligned outer loop (a nop before its label) that keeps its -1 inside (`grid_cell_init`).
- A counter on the struct field (`s->n++` after storing 0) keeps the original's register copy; a local counter
  folds into one induction variable. One value in two C variables (a loop bound and a later count) can move the
  allocation to the original's.
- A pointer local declared inside the loop body gives a per-pass copy and reload (`effects_init_pools`).
- `for (;;) { ...; if (a || b) break; }` keeps both tests at the bottom; `do ... while (x && y)` splits them.

**Branches and blocks:**
- GCC 2.9 does cross-jump, sometimes (verified 2026-11-14, batch r611: `music_cues_update` matched when two switch cases
  ended in the same `step = -1` in the *then* arm of their tests, and cc1 merged them into one store block). A block two
  branches share may be one label reached by `goto`, or two identical statements cc1 merges: try both.
- A `switch` of five or more labels is a jump table here; for the original's compare tree with bodies out of line,
  write nested `if`s that `goto` labelled bodies, in its order (`pad_wait_state_settled`). A branch from one case
  into another's body is a missing `break` in the original.
- The order of an `if`'s arms decides the layout and the branch-likely choice: try both (`rw_file_seek`). A local
  for a pointer both arms use lets GCC hoist its load into the branch's delay slot.
- `do { } while (0)` around a block 8-aligns the label after it (a nop): write the block out plainly.
- A void function ending in a call becomes a sibling call (`j X`); for the original's `jal X`, `jr ra`, put
  `asm volatile("" ::: "memory");` after the call (`movie_alloc_buffers`), but first check it doesn't return a
  value (`inv_combine_accept` returned int).
- The card retry loop: `tries--; if (status >= 0) break; ... } while (tries != 0);` (`card_mkdir`).

**Loads and stores:**
- **A store hoisted above a load it shouldn't pass, or a load moved past a store** (2026-11-16, batch r909: four
  matches): GCC 2.9 orders memory accesses by their alias set, which comes from the type the access is written
  with. A pointer field declared as `unsigned int` shares the set of the other int accesses; a pointer spelt
  `Foo *` in one place and `struct Foo *` in another gets two sets. Write the access with the type the original's
  code treats it as: `*(void **)&rec->pointer = 0;`, or load a list head through `struct ActiveSound **`
  (`mem_tracking_remove`, `message_box_set`, `particle_free`, `sound_slot_link`).
- Independent stores rarely come out in the order written: try the original's order, then its reverse (an
  initialiser's blocks can be emitted back to front, `footprint_add`), then other orders (`menu_view_init`).
- A store in a call's delay slot is a statement before the call: this compiler never moves a store across a call.
- A load the original keeps in its own branch arm: a volatile view, e.g. `*(volatile unsigned char *)&g` when only
  the byte is stored (`missile_lock_lamps`); a value it reloads after a store: `asm volatile("" : "+m"(x));` after
  the store (`screen04_input`). Say why in the file's comment.
- Dead locals and dead stores the original has (unused `RwV3d`s, a store never read) keep its frame size and
  slots: keep them (`debug_draw_sphere`, `movie_frame_upload_and_draw`).
- A constant the original keeps in a saved register from the prologue is a named local (`int lit = 255;`,
  `screen41_draw`); a byte store of -1 is `signed char` (`addiu v1,zero,-1`), of 255 `unsigned char`.

**Registers:**
- The allocator goes by priority `floor_log2(refs) * refs / live_length`: a near tie flips with one use more or
  less, or a shorter live range (`ammo_steer_to_target`). `-dg` shows it: `scripts/cc.sh ee-gcc2.9-991111
  "-O2 -G8 -dg" X.i out.o` writes `X.i.greg` (each pseudo's refs, live length, priority and register).
- **Pinning** (`register int x asm("$17");`, which writes no instruction) is allowed when nothing else gives the
  original's register, as a last resort (a compiler nudge: the owner, 2026-11-12; status.py counts them); say why in
  a `/* nudge: ... */` comment on that line. Pins to callee-saved (`$16`-`$23`) and float (`$f1`)
  registers hold (`memcard_string_to_sjis`, `iris_door_init`). A pin to a caller-saved register (`$2`, `$3`) holds
  only in a small block with no call between the value's set and its use (the card object's vtable in v1 with a `$3`
  pin: `card_startup_check`, `screen62_input`; `boss_message_hook`, `world_lights_destroy`); where a call or
  combining gets in the way it comes out ignored (batch 038). Pinning the other value of a pair (a store pointer
  to `$17`) often gives the first its register too.

**Tools:** `scripts/cmp.py ELF OBJ SYMBOL ADDR --show` is match_check's compare without a counted run. match_check
counts the original's words ours never reaches; `cmp.py`'s "differ in place" is not the score.

## The rules (the gate fails your batch on any of these)

- **Edit only your batch's `src/` files and your results file.** Never edit anything in `include/`, `scripts/`
  or elsewhere, and never create or delete files in `src/`. The lead takes your tree's changes into the main
  checkout (`gate.py collect`), and the gate fails the round on any other change.
- **No git command that changes anything** (no commit, add, stash, checkout, reset, restore). `git diff` and
  `git log` are fine.
- **No declarations in `.c` files**: no `extern`, no function prototypes. Every declaration lives once in
  `include/`. (`OWN(...)` for the file's own gp-relative data is allowed, as `include/rlh.h` says, and `static`
  helpers.)
- **Never write Ghidra's names** (`FUN_...`, `DAT_...`, `LAB_...`, `PTR_...`) in code or comments.
- **Never `"+r"` in inline asm.** Never paste the original's instructions as inline asm to force a match.
  An instruction this compiler can't produce from C (VU0's macro ops, the MMI packs such as `pexew`/`ppacw`, `pcpyld`) is written as a short inline asm block doing just that operation, as the game's own source must have (the lead, 2026-11-12; about 100 files already do it for VU0). The ban is on pasting ordinary instructions to force a match.
- Never touch `../run_like_hell_bevy` (reading its `docs/research/function-notes.tsv` is fine) or any savestate.

## When a header is the problem

Often the only thing left is a declaration (the first group of lessons above; also `AT` where it should be
`AT_ABS`, or the reverse, and a struct field's type). You can't edit `include/`, but you can **try** the change:

    mkdir -p build/pass2/NNN/inc && cp include/HEADER.h build/pass2/NNN/inc/
    # change the declaration in build/pass2/NNN/inc/HEADER.h
    RLH_INCLUDE=$PWD/build/pass2/NNN/inc python3 scripts/match_check.py src/NAME.c

(`RLH_INCLUDE` is searched before `include/`. If the change seems to have no effect, another header includes
the original: copy that one into the same directory too.) If it matches, or gets closer, hand it to the lead in
the form its tool takes:

    mkdir -p build/pass2/NNN/proposal/include build/pass2/NNN/proposal/src
    cp build/pass2/NNN/inc/HEADER.h build/pass2/NNN/proposal/include/    # only the headers you changed, whole
    cp build/pass2/NNN/NAME.c build/pass2/NNN/proposal/src/NAME.c       # the version that matches with it

and write the change (the header, the old and new line) under "Header changes for the lead" in your results
file, with what match_check said with it. `src/NAME.c` itself must still build against the real headers, as the
best version without the change.

## The first line of each file

The first line states the verdict, after `NAME 0xADDRESS: `, and the gate checks it against match_check. Set it
with `python3 scripts/verdict.py src/NAME.c` (it runs match_check itself; that run doesn't count toward the limit):
- on a new MATCH, add `--why "since ..."` (what made it match); it writes
  `byte for byte the original's (match_check.py: MATCH, DATE, since ...).` and prints the old reason it dropped:
  take any text about that reason out of the rest of the comment;
- on a NO MATCH it writes
  `UNCHECKED (match_check.py: NO MATCH, N words differ, ours X words, original Y; WHAT STILL DIFFERS).`, keeping
  the reason already there; when what still differs has changed, give the new one: `--reason "..."`.

The verdict's parenthesis must close after the reason (`verdict.py --check src/NAME.c` says when it doesn't).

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
       (each: the header, the exact old and new line, what match_check said with it, and that the proposal
       is in build/pass2/NNN/proposal/; or "none")

       ## Far off
       (each function you stopped at 15 runs, one line: `NAME: KIND: what keeps it far off`, KIND one of stack
       frame, block order, register choice, inlined call, switch, loop shape, float, declaration, other; or "none")

       ## Lessons
       (a compiler behaviour you learned that would help on other functions; or "none")

3. Your final reply, at most 10 lines: each function's before and after, and any header change you propose.
