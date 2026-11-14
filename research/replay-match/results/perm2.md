# Matching the replay-checked, helper perm2 (changes from decomp-permuter, build/minimise2/)

All 14 functions now MATCH by `scripts/match_check.py`. `gate.py self` on the 14 files says `self check: OK`.
No header was changed. Run counts are match_check runs (the verdict runs are not counted).

| function | before | after | runs | note |
|---|---|---|---|---|
| actor_list_push | NO MATCH 13 | MATCH | 4 | The diff alone was not enough: the permuter's base had a longer shape. Needed: a local `struct Actor **next_slot` (the tag form matters: with `Actor **` it stayed at 13 words) used for the next-slot store and reused as `&list->first`, and the new first element in a local. The other temporaries of the try (prev slot, `new_var3`, `new_var4`) were not needed. |
| anim_clip_register | NO MATCH 42 | MATCH | 2 | `free_entry = (set = record->word[7]);` must come **before** `if (!clip) return;` (the diff's context did not show the order). |
| beam_segment_param | NO MATCH 2 | MATCH | 1 | The 1e-6 threshold and `p` in locals; each product with the point's offset first. |
| bolts_update | NO MATCH 26 | MATCH | 3 | The diff's added `generation = 0` was already in the file, before `bolt->next = free`. What matched: it moved to the end, `age` is read into a local before the compare, and the unlink goes through `*bolt->prev_link` (no `link` local). No store was added. |
| effect_alive | NO MATCH 18 | MATCH | 9 | The instance address and the compare's result in locals, `alive` returned through a local, and the generation-0 arm written as `if (alive \|\| index) return 2; else return 2;` with `alive` not yet set (see behaviour list). With `alive = 0`, or `handle`, or `instance` in that test: no match. |
| hud_level_setup | NO MATCH 9 | MATCH | 5 | The `short RpClumpForAllAtomics` declaration is a header change (`include/renderware.h`, the preprocessed diff's line); copied into a header dir it gave 7, and with the screen loop's `if (screen->level_setup) entry++; else entry++;` (in the try's base) it matched. Without the header edit, the call made through a cast `((short (*)(void *, void *, void *))RpClumpForAllAtomics)(...)` matches too, so the file builds against the real headers and matches. |
| inventory_free_all | NO MATCH 16 | MATCH | 1 | `none = -1;` before the class loop, and the index `classes[i = n] = none`. |
| ipu_ring_get_write_spans | NO MATCH 29 | MATCH | 1 | `used_plus_2 = ring->used_sectors + 2` inside the expression, `buffer` local for the wrap arm, and `*len1` stored before `*len2` in the first arm (those last two were in the try's base, not in the diff). |
| level_persist_restore | NO MATCH 13 | MATCH | 4 | The diff's one-pass do-while around the checkpoint save, plus (from the try's base) `card_object->vtable->init.adjust++; ...adjust--;` after the card-save restore. Without the adjust pair: 65 words. The try's `short *new_var` for the health store was not needed. |
| movie_run_playback | NO MATCH 4 | MATCH | 1 | `movie_threads_start(name)` before a one-pass do-while holding the other calls, and an unused local `state = &movie_mpeg_state`. |
| movie_timer_delta | NO MATCH 6 | MATCH | 1 | The else arm: a do-while that runs once (flag `again = 0`), then `*last = now;` again. |
| scout_pod_grow | NO MATCH 11 | MATCH | 3 | `(records = model_records)[...]` inside the expression, and `grow` read after the age is added (the second part was in the try's base, not in the diff). |
| sections_mark_visible | NO MATCH 30 | MATCH | 2 | `d = 0` first and `door_portal_count > d`; plus (from the try's base) the far-section test, `i++` and the jump in a one-pass do-while. |
| segment_closest_param_xz | NO MATCH 2 | MATCH | 1 | Products written as `(p->x - a->x) * dx + (p->z - a->z) * dz`. |

Note: for several functions (actor_list_push, anim_clip_register, bolts_update, hud_level_setup, inventory_free_all,
ipu_ring_get_write_spans, level_persist_restore, movie_timer_delta, scout_pod_grow, sections_mark_visible) the diff
was against a permuter base that already held other odd changes the real file did not have. I read the whole try
in `research/permuter/tries/NAME.c` and carried over what the match needed.

## Behaviour changes (every change that is not only an alias or a reorder)

- **level_persist_restore (a fix):** after the card-save restore (load mode 2 or 3, not 4) the original raises
  `card_object->vtable->init.adjust` by one and lowers it again. The old C did not. The net value is the same, but
  the loads and stores now happen. The file's comment says "fix".
- **anim_clip_register:** reads `record->word[7]` before the "no clip" return, as the original does. A plain load,
  with no visible effect.
- **bolts_update:** the `generation = 0` store moved from before `bolt->next = free` to the end of the arm
  (same stores, new order). The file already had this store, so the diff's "adds a store" did not apply here.
- **effect_alive:** in the generation-0 arm both outcomes return 2, but the test reads the local `alive` before it is
  set. That read of an uninitialised value is harmless here (the value cannot change the result), and it is the
  only form that matched.
- **movie_timer_delta:** the else arm stores `*last = now` twice (once in a do-while that runs once). Same final value.
- **ipu_ring_get_write_spans:** in the "fits" arm, `*len1` is now stored before `*len2` (two different outputs).
- **inventory_free_all:** a dead store `i = n` in the class loop.
- **movie_run_playback, hud_level_setup, sections_mark_visible:** a dead local (`state`), a call through a cast to a
  `short`-returning function type (the result is ignored), and a `d = 0` that is overwritten before use. No change
  in what the function does.
- **level_persist_restore, movie_run_playback, sections_mark_visible:** the added one-pass `do { } while (0)` blocks only
  change the code shape.

## Header changes for the lead

Optional, none needed: `include/renderware.h` line 173, old `void RpClumpForAllAtomics(void *clump, void *callback, void *data);`,
new `short RpClumpForAllAtomics(void *clump, void *callback, void *data);`. With it (and the plain call), `hud_level_setup`
matches too (proposal in `build/pass2/perm2/proposal/`: the header and the plain-call version of the file). It would let the
cast in `hud_level_setup.c` go. I did not check whether it changes the compiled code of any non-matching file.

## Far off

none

## Lessons

- A local typed `struct Actor **` and one typed `Actor **` compile differently in `actor_list_push` (the store through the
  first form is treated as possibly changing `list->first`, so GCC reloads it, as the original does).
- A `minimise2` diff is against the permuter's base, which can hold earlier changes the real file lacks: check the
  whole try (`research/permuter/tries/NAME.c`) when the diff alone does not match.
- `RLH_INCLUDE` needs the whole `include/` copied into its directory when a header is included by other headers
  (quoted includes look in the including header's folder first).
