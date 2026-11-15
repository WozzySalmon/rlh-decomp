# Matching the replay-checked, batch rperm2

The permuter's tries carried in by hand (research/permuter/tries/). Every change below was found by comparing the
try's function body with `src/NAME.c`'s and making only the changes that matter, keeping our names, macros and
comments; the free loop (`MATCH_BUILD=1 scripts/build.sh` + `scripts/cmp.py`) was used for the search, so the
match_check runs are the final checks only.

| function | before | after | runs | what made it match, or how close and what is left |
|---|---|---|---|---|
| ingame_menu_journal_tab_draw | NO MATCH 120 | MATCH | 1 | The page's models read through `menu_page_models[page = 5][i]` (the page number assigned in the loop test) with the two fading calls and the `id` read through an inline helper that adds the record offset to the page records, its labels through `menu_automap_texts[90]` with a pen pointer 8 bytes into each 12-byte line (-8 string, -4 x, 0 y), and the two label colours as this file's `OWN` gp data: exactly the shape that made its sibling ingame_menu_goals_tab_draw match (`while` loop, no `if` + `do ... while`). |
| sparks_draw | NO MATCH 5 | MATCH | 1 | The pool's address has to be formed in `$3` and copied to the loop's index (`lui v1` / `addiu v1,v1` / `daddu s0,v1,zero` at +0x84). Written plainly this compiler builds it in `$2`, or straight into the index with no copy; a `register int pool asm("$3")` nudge (set in one statement, read in the next, no call between) gives the original's words. The permuter's useless `end = (addr = burst); end = end + ...` split was what made the copy appear at all, so the pool value is kept as its own local. |
| inv_info_draw | NO MATCH 12 | MATCH | 1 | The filled chip count is a plain `int` local: the earlier `register int filled asm("$19")` pin was itself the reason it didn't match (the allocator gives it s3 anyway). Nothing else was needed. |
| shield_effect_attach | NO MATCH 8 | MATCH | 2 | Two changes. (1) The second to fourth colour bytes' offsets go through a file-local `static __inline__ char *shield_effect_at(int offset)`, so the offset is added to the table's address at run time and each store rematerialises `%lo` from the `$t6` that holds `%hi`; written into the expression (`(char *)shield_effects + 8 + e * sizeof`) the compiler folds it into `lui %hi(shield_effects+K)` (3 words; the first colour byte, at +4, and the flash count, at +0x14, keep their plain form, which already matched). (2) The second float's offset 0xb8 is kept in a variable and the pointer computed before the `active` store, which gives the original's store order and the two register copies (`addiu a1,zero,1` / `addu a0,v1,v0` / `daddu v1,a0,zero` / `sw a1,352(a0)` / `swc1 $f13,184(v1)`). |
| script_effects_statics_init | NO MATCH 17 | MATCH | 2 | Three empty `do { } while (0)` statements: before `next_c`, as the `for (d = ...)` loop's body, and before `next_f` (`do { } while (0)`, not `do { ; } while (0)`: both match, the former reads better). loop.c left these loops unoptimised, so the 8-byte alignment of their labels is not in loop notes; each empty statement brings back one of the original's alignment nops. All statements stay where the source had them (the try wrapped the whole `c` block in a `do ... while (0)` instead, which was not needed). |
| inventory_weapon_by_order | NO MATCH 8 | MATCH | 1 | The weapon slots are read as the `weapons` member of one `struct ItemAndWeaponTables` after `item_table` (one base register, the 160 added once: `addiu a1,v0,160`), as inventory_weapon_count and cheat_weapon_held do. The try's `(unsigned char)order` cast was a red herring (the original's `lbu` of `w->slot` comes out anyway). |
| sound_occlusion_update | NO MATCH 104 | put back (best 1) | 0 on attempts, 2 to confirm the restored file | The permuter's try is 1 word short of a match everything else included: it reads `bits_88` as one 64-bit value (`ld`/`sd` off +0x88, `dsll`/`dsra32` for bit 9; the disassembly prints offsets in decimal), reads `v->flags` before the `asm volatile("" ::: "memory")` barriers, and reaches `sound_occlusion_test` gp-relative (that needs `OWN(0x40fb04, int (*sound_occlusion_test)(RwV3d *, RwV3d *, float *));` in the file: with the header's plain `extern` it is `lui` + `addiu` + `lw`). The last word is `lb v1,52(s1)` where the original has `lhu v1,52(s1)` for `sound_system.occlusion_fade`: the try declares that value `char` (a truncating read, so it can never match), and every 16-bit form of it makes GCC 2.9 reorder the tail's four independent stores (ours: to, total, from, left; the original: total, to, left, from), which costs 5 words. |

## Header changes for the lead

none

## Far off

`sound_occlusion_update: block order: local-alloc's reorder of the fade tail's four independent stores (5 words); the
only form found that keeps the original's order loads the fade length as `lb` instead of `lhu`, i.e. it truncates.
Everything else in the function (the 64-bit `bits_88` accesses, the two `asm volatile("" ::: "memory")` barriers, the
three register pins, the gp-relative tester) is in research/permuter/tries/sound_occlusion_update.c and was verified
word for word against the original with the free loop.

## Lessons

- **A "schedule" difference in a straight-line block is not necessarily the scheduler's** (inferred, sound_occlusion_update):
  `-fno-schedule-insns` still showed the reordered stores, and so did `-fno-schedule-insns2 -fno-delayed-branch`, so the
  order is set before sched.c, most likely by local-alloc's block allocation, which packs a block's independent
  statements by their quantities' live lengths. The knob found for it is the *mode* of the value: a QImode `char`
  gave the original's order where HImode and SImode did not. Check the flags before blaming sched.c.
- **A dead reload inside a block** (`lw a0,156(s0)` at +0x110 of sound_occlusion_update, whose value is overwritten by
  the reload at +0x12c) is the label's reload hoisted into the block by that same pass, not a C statement: do not add
  a read to "explain" it.
- **The `$t6` high-part form** (a store's `addiu v0,t6,%lo(sym)` then `addiu v0,v0,K`) needs the field offset to be a
  run-time add on the symbol's address: writing `(char *)sym + K + index * size` folds K into `%hi` and loses it. A
  file-local `static __inline__` that adds the offset (an inlined call) reproduces it (shield_effect_attach, 5 words).
- **Check whether an old nudge is still needed**: inv_info_draw's 12 words were entirely a stale
  `register int filled asm("$19")`; the same variable is allocated to s3 without the pin. A pin left from an earlier
  pass can be the whole difference.
- **A global reached gp-relative only inside a function that also takes its address form differently** (the occlusion
  tester at 0x40fb04) needs `OWN` in the .c even though the header declares it `AT`: sound_occlusion_update's try only
  lined up once that was added (worth 1 word there, but it stays a NO MATCH).
