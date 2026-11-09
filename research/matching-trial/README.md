# Matching trial (2026-11-08)

Can functions the replays never reach be written as C that compiles to the original's exact instructions, so they
need no savestates or playing to verify? 20 functions with no C yet and no coverage (`research/coverage-map.tsv`,
`ran` = 0), picked at random by size: 5 under 64 B, 5 of 64-127 B, 6 of 128-255 B, 4 of 256-511 B. Each got a time
box (about 20 min under 256 B, 35 min above). Four agents worked them in parallel; every result was then re-checked
with `mcmp.py` (strict: keeps the delay-slot nop, compares every target word, relocated fields masked; it
tolerates one known assembler difference, below in "Assembler nops").

## Result: 15 of the 18 real functions match (83%), one of them except for assembler nops; 2 of the 20 aren't C

| Function | Bytes | Result | Check runs |
|---|---|---|---|
| screen05_enter | 20 | MATCH | ~12 (the first one: learning the gp rule) |
| sound_voice_get_channel | 48 | MATCH | 1 |
| matanim_models | 48 | MATCH | 1 |
| sndcmd_set_bank_spu_address | 56 | MATCH (the target's 14th word is alignment padding after the tail jump) | 1 |
| pool_build_free_list | 88 | MATCH | 1 |
| journal_entry_message | 92 | MATCH | 2 |
| movie_audio_start | 112 | MATCH | 2 |
| platform_stop_point | 132 | MATCH | 2 |
| automap_save_vertex_colours | 140 | MATCH | 5 |
| overlay_instance_node_create | 208 | MATCH | 2 |
| journal_goals_input | 232 | MATCH | 3 |
| actor_walk_until_distance | 248 | MATCH (its 59 words of code; the last 3 of the 248 B, an alignment `nop` and an `addiu sp,sp,80; nop` that no branch in the function reaches (inferred: dead), aren't compared) | 4 |
| cutscene_draw_subtitle | 304 | MATCH, but with one unnatural trick: one word declared under two names (first read absolute, later reads gp-relative) | 7 |
| inventory_weapons_refresh | 344 | MATCH | 5 |
| stick_set | 100 | CLOSE: 2 of 25 words (two instructions swapped) | 14 |
| movie_run_playback | 72 | CLOSE: 6 of 18 (argument setup before a call scheduled differently) | ~16 |
| wave_add_far_alt | 264 | CLOSE: tail differs, ours 65 words vs 66 (the original reloads a global and uses `bnel`) | ~14 |
| creature_weapon_offset | 456 | MATCH except 4 hazard `nop`s our assembler adds after `li.s`'s `mtc1` (ours 118 words vs 114; see "Assembler nops"; `--strict` fails it) | 6 |
| matrix_copy_rows | 16 | NOT-C: a fragment that jumps into another function's tail | - |
| entry | 176 | NOT-C: crt0 startup assembly (`syscall`, `ei`, `sq` bss clear) | - |

Per-group details and lessons: `results-A.md` to `results-D.md`. Two functions are in no group file:
`screen05_enter` (its notes are its `.c` header and the gp rule below) and `matrix_copy_rows` (not C, so no candidate).

## What it means

- Matching is cheap here: most matches took 1-5 compiles and a few minutes. EE GCC 2.9 is predictable.
- **Our assembler isn't quite the game's:** it adds a wait `nop` in one case where the game's has none (below,
  "Assembler nops"). Only `nop`s differ, so behaviour is the same; the check tolerates that one case for now.
- **What the check doesn't prove:** relocated address fields are masked, so a match confirms the code but not that
  each `lui`/`jal` points at the right global or function. Resolving relocations against the Ghidra symbol addresses
  would close that.
- Matched files use plain `extern` for other files' globals and `static` for the file's own gp-relative ones, which
  differs from `src/`'s `AT(...)` convention; merging them into `src/` needs that reconciled.

## Compiler rules learned (verified by the matches above unless marked)

Globals:
- **gp-relative access (`lw v0,-N(gp)`) is the file's own small global:** define it `static` in the candidate.
  Other files' globals appear as `lui` + `%lo` pairs: declare them as a plain `extern` in the candidate. `src/`'s
  `AT(...)` headers put them in `.data` and give a different `lui`/register form; a plain `extern` gives the
  assembler-macro form (`lui at` for stores) the game uses.
- "macro used after .set nomacro" at build: an extern load landed in a delay slot; that variable is really a
  gp-relative `static` of this file. Exception: float constants from other files need `AT(...)` (results-A).
- A global reached as `N(base)` off the same `lui` as another global is **one object**: declare one struct covering
  both and index it, not pointer increments (automap_save_vertex_colours).
- Pad and other struct globals: when the target does `addiu r,base,-N` then field loads, access the struct member
  (`pad_ports[0].analog[1]`), not a header alias for the field (journal_goals_input).
- A word read once absolutely and later gp-relative needed two declarations (cutscene_draw_subtitle; unnatural,
  probably a sign the file boundaries are not yet known).

Code shape:
- GCC narrows a word load that only feeds a byte store to `lbu`; a named local keeps the `lw` (screen05_enter).
- Load or store order off by one swap: hoist one operand into a named local (actor_walk_until_distance).
- Independent stores come out in source order; `a->x = a->y = a->z = 0` stores z, y, x.
- `*out = *in` on an `RwV3d` gives `ldl/ldr/sdl/sdr`; member-by-member copies give the game's `lwc1/swc1`.
  A big struct copy is a plain `ld/sd` loop only when both sides are 8-byte aligned (a zero-length `long align8[0]`
  member did it; wave_add_far_alt).
- The original re-reads globals after calls: write `table[i]` out each time instead of caching it in a local.
- Branch polarity follows which arm is written first; `case` order in the source is the block order.
- A tail call duplicated in two branches: write the `if (x) call()` inside each branch.
- Up to 8 integer arguments go in a0-a3, t0-t3: a call that sets t0-t2 has 7 parameters. `dli` means a `long`.
- Signed `(x / 1024) * 1024` gives `addiu 1023; movn; sra; sll`: write the divide, not shifts.
- Declarations at the top of a block (old GCC).

Not fixed (open):
- **The game's assembler** (which build, below): tolerated in the check, not reproduced.
- Argument setup scheduling before a `jal` (movie_run_playback) and a reload the original keeps but ours merges
  (wave_add_far_alt): no source change moved them in the time box.

## Assembler nops (2026-11-08)

**Resolved the same day:** the game's assembler is SN Systems' `ps2eeas`; the match build uses it and tolerates
nothing (`research/matching-run/README.md`, "The assembler"). The counts below are how it was found.

The MIPS assembler inserts a `nop` where an instruction would read a register too early. Each cell below is "with
a `nop` / without", counted by a script over the disassembly (the operand match is textual, so the counts are
close, not exact): for the game, its whole `.text` (libraries included); for an assembler, all 1395 `src/` files
from the same compiler output, only the assembler changed.

| Where | The game | 991111 (`build.sh`) | 991111-01 | 2.96 |
|---|---|---|---|---|
| after `mtc1 $fN`, next instruction uses $fN | 1811 / 53 | 943 / 0 | 1 / 942 | 1 / 885 |
| after `mtc1 $fN`, next uses only the partner $fN^1 | 12 / 248 | 122 / 21 | 0 / 143 | 0 / 143 |
| between `c.cond.s` and its `bc1t`/`bc1f` | 2091 / 11 | 1142 / 3 | not counted | 0 / 1145 |
| after `mfc1`, next uses the register | 68 / 130 | 51 / 0 | not counted | 0 / 51 |

- None of the three is the game's. 991111 differs in the partner row (and `mfc1`, where the game is mixed),
  so it stays the build's assembler. `-01` matches 15 of the trial, but on the `src/` functions where it and
  991111 differ, 991111's instruction sequence is the closer to the original 252 times to its 85.
- 991111's options (`-mips3`, `-mcpu=5900`/`-m5900`, `-m4650`, `-64`, `-O`) don't change the partner rule; `-mips4`
  does, but also drops the `c.cond` nop the game keeps (`actor_walk_until_distance` then fails). Debian's
  binutils 2.44 (`-march=r5900`) expands macros differently and breaks almost every match.
- Between 991111 and -01, every `src/` file's instructions are identical apart from `nop`s (verified, all 1395),
  so that choice can't change behaviour; the swap checks were all done on 991111 builds and stand either way.
- **What `mcmp.py` does about it:** when the strict compare fails, it drops ours' `nop`s after `mtc1 $fN` whose
  next instruction names $fN^1 and not $fN, re-aims the branches that span them, and compares again. A match that
  way is reported with the dropped offsets; `mcmp.py --strict` turns it off.
- **Open:** the game's assembler is probably another EE binutils build that treats each float register on its
  own (inferred). Finding it, or a pre-pass on the `.s` that skips the partner nop, would make these true byte
  matches.

## Files

Superseded for new work by `scripts/match_check.py` (2026-11-08), which also checks every address and works on
`src/` files in the match build (`include/rlh.h`: `AT`, `AT_ABS`, `OWN`). The trial's tools stay as they were used:


- `<name>.c`: each function's candidate (a header comment gives the result).
- `check.sh FILE.c [NAME]`: builds the file the game's way, prints the per-instruction view (`scripts/cmp.py`, `!` =
  differs) and the verdict from `mcmp.py` (strict but for the partner `nop`s above; exit 0 = MATCH). Use the verdict line: `cmp.py` alone drops the
  delay-slot nop and miscounts the alignment nop after a tail jump.
