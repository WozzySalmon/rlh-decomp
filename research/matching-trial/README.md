# Matching trial (2026-11-08)

Can functions the replays never reach be written as C that compiles to the original's exact instructions, so they
need no savestates or playing to verify? 20 functions with no C yet and no coverage (`research/coverage-map.tsv`,
`ran` = 0), picked at random by size: 5 under 64 B, 5 of 64-127 B, 6 of 128-255 B, 4 of 256-511 B. Each got a time
box (about 20 min under 256 B, 35 min above). Four agents worked them in parallel; every result was then re-checked
with `mcmp.py` (strict: keeps the delay-slot nop, compares every target word, relocated fields masked).

## Result: 14 of the 18 real functions match (78%); 2 of the 20 aren't C at all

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
| creature_weapon_offset | 456 | CLOSE: identical except 4 hazard `nop`s our assembler adds after `li.s`, ours 118 words vs 114 (see below) | 6 |
| matrix_copy_rows | 16 | NOT-C: a fragment that jumps into another function's tail | - |
| entry | 176 | NOT-C: crt0 startup assembly (`syscall`, `ei`, `sq` bss clear) | - |

Per-group details and lessons: `results-A.md` to `results-D.md`. Two functions are in no group file:
`screen05_enter` (its notes are its `.c` header and the gp rule below) and `matrix_copy_rows` (not C, so no candidate).

## What it means

- Matching is cheap here: most matches took 1-5 compiles and a few minutes. EE GCC 2.9 is predictable.
- **Open toolchain question:** `creature_weapon_offset` shows the assembler adding a hazard `nop` after `li.s` where
  the original has none. If that holds for every float-constant function, the build setup is subtly off for them. `build.sh` already
  uses the release's own assembler (`as` 2.9-ee-991111), so its flags are the likelier cause (inferred, untested); worth settling before a wider run.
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
- **Hazard nops after `li.s`** (creature_weapon_offset): our assembler adds a nop where the original has none.
  The assembler is the release's own, so probably its flags (inferred); settle this before a wide run.
- Argument setup scheduling before a `jal` (movie_run_playback) and a reload the original keeps but ours merges
  (wave_add_far_alt): no source change moved them in the time box.

## Files

- `<name>.c`: each function's candidate (a header comment gives the result).
- `check.sh FILE.c [NAME]`: builds the file the game's way, prints the per-instruction view (`scripts/cmp.py`, `!` =
  differs) and the verdict from `mcmp.py` (strict; exit 0 = MATCH). Use the verdict line: `cmp.py` alone drops the
  delay-slot nop and miscounts the alignment nop after a tail jump.
