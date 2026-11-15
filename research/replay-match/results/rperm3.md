# Matching the replay-checked, batch rperm3

| function | before | after | runs | what made it match, or how close and what is left |
|---|---|---|---|---|
| camera_light_setup | NO MATCH 3 | put back, unchanged (best 3) | 0 | Order only: ours has `addiu v0,s2,lo` / `sw zero,lo(s2)` (the room ambient's colour) / `addiu v1,zero,1` / `lw a0,world_ambient_swap`; the original has the two constants and the load before the colour store (`addiu v0` / `li 1` / `lw` / `sw zero` / `sw v1,16(v0)`). Store order among the five is right (0,16,8,4,12). Source orders (colour last, flags first, colour after the radius, all five in a `do/while(0)`) all made it worse (5 to 9 words), and a `volatile` colour store changed nothing (still 3). |
| inventory_find_weapon | NO MATCH 8 | MATCH | 1 | `tables->weapons[i]` with `tables = (struct ItemAndWeaponTables *)item_table` instead of `weapon_slots[i]`: the original reaches the weapon table from item_table's one base (`lui 0x2c` / `addiu -30208` / `addiu a1,v0,160`) instead of `AT(0x2b8aa0)`'s own `lui`/`addiu`, and the 160-byte addiu fills the slot where ours had an alignment nop. Same words as cheat_weapon_held. |
| message_box_set | NO MATCH 4 | put back (best 2) | 0 | Best: `message_box.zero_54 = 0; message_box.zero_08 = 0;` (the source order swapped) fixes the two zero stores. Left: ours emits `sw s3,lo(v1)` then `addiu v0,v1,lo`; the original emits the `addiu` first. With `-fno-schedule-insns2` that pair is already in the original's order (the rest of the function then differs, 25 words, so it is not a pure-sched2 case), and no C shape tried moved it (a pointer local for all six stores made it 33 words, a barrier before the first store changed nothing). |
| muzzle_light_template | NO MATCH 15 | put back (best 2) | 0 | Best is the permuter's shape: `word42 = -1` written with the other -1s near the end, and the tail stores from `new_var` (a second pointer to the record) so `word43..45 = -1` stop being hoisted into the middle of the zeros. Left: the `-1` store at +0xb4 (`sw a3,180(v0)`) is one slot above the `li a2,3` (`addiu a2,zero,3`) where the original has it below. `-fno-schedule-insns2` gives 0 words, so again the pre-sched2 order is exactly the original's and sched2 swaps the pair; a memory barrier before each of the 21 stores was tried (each 10 to 26 words), and so was moving `word42` to the head of the run (15 words) and just after `kind` (13). |
| npc_take_item | NO MATCH 21 | put back (best 2) | 0 | Best is the permuter's shape: the velocity's `y` store written before `x` (so one `lwc1` of the zero vector serves both), `giver` re-read through `&giver`, and the state's address taken in the `else` arm. Left: ours stores `4(v0)` then `240(s0)` (y then x); the original stores `240(s0)` then `4(v0)` (x then y), the same two words otherwise. Writing the stores x,y in C gives the original's order but an extra `lwc1` (52 words against 51) whatever order the three `zero` components are set in. |
| player_start_clip_unless_playing | NO MATCH 22 | put back; MATCHes with the player.h change below (proposal) | 1 | The original has no frame and ends with a tail `j actor_start_clip` and a bare `jr ra`: the function returns nothing. With `void` in player.h and the head `if (a == clip && playing) return;` / `else` / `actor_start_clip(...)` at the end it is MATCH (19 words, 1 address right). The `int` header cannot produce it: any `return 0` sets v0 and kills the tail call (`int` plus falling off the end instead gives a `jal` and 11 words). |
| health_item_message | NO MATCH 23 | MATCH | 1 | `SpecialItemData *item = (SpecialItemData *)ACTOR_DATA(actor); ... item->amount` (the word at actor+0x184, which the original reaches as `addiu v1,actor,360; lw a3,28(v1)`, i.e. the item's amount, not a Weapon's mode_flags); and `if (used == 0x23) message = used = 0x20;` with `used = message` before it, so the 0x23 test stays a `beql` with the 0x20 as its annulled delay slot instead of the `xori`/`movz` GCC if-converts the single store into. |

## Header changes for the lead

`include/player.h`, line 134:

    int player_start_clip_unless_playing(Player *p, int a1, int a2);   /* 0x137568 */
    void player_start_clip_unless_playing(Player *p, int a1, int a2);   /* 0x137568 */

What it does: with it, `python3 scripts/match_check.py src/player_start_clip_unless_playing.c` says
`MATCH (19 words, 1 addresses right)`; with the `int` line it cannot match (the original's tail call and its
`jr ra` that returns v0 untouched are only produced for a function that returns nothing). All 11 call sites in
`src/` use it as a statement, and the original proves the type: it tail-calls and never sets v0.

Caveat, which may be why the lead drops it: the change moves one word in a file that does not match.
`player_start_weapon_draw_or_stow` goes from `li v1,18` to `li v2,18` (0x80, one register, nothing else), its
count is 38 different words either way, and the other three callers' `.text` is byte-identical (checked by
building each with and without the header copy). If the lead's rule is strict about that one word, the file
stays NO MATCH 22 and this is only a note.

The proposal is in `build/pass2/rperm3/proposal/include/player.h` (whole header) and
`build/pass2/rperm3/proposal/src/player_start_clip_unless_playing.c` (the version that matches with it). The
trial copy used with `RLH_INCLUDE` is `build/pass2/rperm3/inc/player.h`. `src/player_start_clip_unless_playing.c`
itself is back as it was (the `void` version does not build against the real header).

## Far off

none (no function was stopped at the run limit; camera_light_setup, message_box_set, muzzle_light_template and
npc_take_item stopped because their last 2 or 3 words are an instruction-order choice of the post-reload
scheduler, see Lessons)

## Lessons

- **A store can sit one slot too high in sched2 (the post-reload scheduler) while every earlier pass has it
  right, and no source barrier can reach between it and its neighbour.** muzzle_light_template is the clean
  case: with `CFLAGS_EXTRA=-fno-schedule-insns2` the best shape is 0 words, the whole function word for word;
  with sched2 on its one store moves a slot up past a constant's materialisation (`sw a3,180(v0)` above
  `addiu a2,zero,3`). camera_light_setup's colour store and message_box_set's `addiu v0,v1,lo` are in the
  original's place with sched2 off too (those builds are 18 and 25 words overall, because sched2 is what puts
  other regions right). A barrier would have to sit between the two insns in the pre-sched2 stream, but sched1
  has already lifted the store from a statement far below, so the barrier positions that land between them move
  the store out of the head of the run as well (all 21 positions tried on muzzle_light_template: 10 to 26 words,
  and moving `word42` to the head or after `kind`: 15 and 13). Next: `-dS` on the pair, and a shape that changes
  what sched1 lifts.
- **The two `+0x184` views of an actor's data block are different fields by meaning and the same word by
  address**: `Weapon.mode_flags` and `SpecialItemData.amount`. health_item_message's original reads the amount
  off the `addiu sN,actor,360` base (`lw 28(v1)`), and writing `item->amount` through `ACTOR_DATA(actor)` is what
  makes the base appear; the value was never wrong, only the name.
- **An `if` whose body is one store gets if-converted into `movz`/`movn`, and a second (dead) store in the body
  stops it.** health_item_message's original branches (`beql a2,v0,...` with the `addiu a2,zero,32` in the
  annulled delay slot). `if (used == 0x23) used = 0x20;` alone gives `xori`/`movz` and 11 words; writing the
  parameter back in the same statement (`message = used = 0x20;`) keeps the branch and matches. Worth trying on
  other `cond ? a : b` shapes that come out 9 to 11 words short.
- **A table that sits inside a bigger record must be reached from the record's base.** inventory_find_weapon's
  `weapon_slots` has its own `AT(0x2b8aa0)`, but the original's `lui` is item_table's page and its 160 arrives as
  an `addiu`, which also fills the alignment nop the direct form needs; `inventory.h`'s
  `struct ItemAndWeaponTables` cast, as cheat_weapon_held uses, is the shape (8 words to 0).
