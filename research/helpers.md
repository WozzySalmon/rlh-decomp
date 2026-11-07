# Helpers' run (2026-11-06 to 11-07)

After the pilot (`pilot.md`), the owner asked for as much as possible with
Sonnet helpers. Every game function the replays reach, 1 KB or smaller and
not yet done, was listed by address and cut into 50 batches of about 20
(`coverage-map.tsv`, ordered by how many the port cites). Twelve rounds of
four or five helpers each took one batch apiece, wrote the C and checked
it with `swap_check.py --reaching`. After each round the lead rebuilt every
file, rechecked the new files and every older one whose built code had
changed, over all 109 cases, and committed one function per commit.

## Result

- **980 functions written by the helpers**, 1,002 in `src/` with the
  pilot's (and two older test files). Of the 2,701 game functions, 1,095 are reached by the replays:
  all of those up to 1 KB are done. The 88 reached functions over 1 KB
  followed (below), so every reached function now has its C.
- **None DIFFERS.** 956 are SAME over the 109 cases, most on the paths the
  replays reached only. **24 are written but never reached** in 300
  updates (the commits say "unchecked"): actor_face_point_full,
  actor_move_body, actor_turn_full, anim_frame_pose_to_keys_cb,
  automap_input, automap_reset_cache, camera_free_look, cnd_test_inventory,
  ingame_menu_input_automap_tab, inventory_find, list_free_all, list_init,
  matrix_to_quat, model_find_skin, quat_slerp, quat_to_matrix,
  screen33_enter, screen33_exit, screen65_enter, screen65_exit,
  screen65_input, special_item_init, vec3_bounce_off_plane,
  water_shot_ripple.
- `npc_state_idle`, `npc_advance_script_list`, `npc_wait_step`,
  `npc_state_talk` (and `npc_state_oneshot`) are cases of `npc_update`'s
  jump table, not functions: they are inside `src/npc_update.c`.
- **Time:** 17:30 to about 02:40, 9 hours for 980 functions. A helper took
  12 to 55 minutes for its batch (most of it the checks, up to five at
  once on the machine); a round's full check took 3 to 5 minutes. One
  check of all 1,001 at once was stopped after 37 minutes without a case
  done: with that many swapped, the stack scrub stops the interpreter
  every few instructions. Check in rounds instead.

## The functions over 1 KB (2026-11-07)

The owner asked for these next. Five rounds of five or six helpers (one to
six functions each, 1 to 9 KB; `script_run_actions`, 9,276 bytes, alone),
same check and commits as before.

- **88 written, none DIFFERS.** 87 are SAME on the paths the replays
  reached, `anim_compressed_key_add` is never reached. Coverage is often
  low for the big ones (`platform_update` 43 of 521 instructions,
  `cnd_combine` 79 of 509, `card_list_save_dirs` 31 of 418,
  `script_run_actions` about half): the rest is written from the
  disassembly and unchecked. About 4 hours (02:40 to 06:45); a helper
  took 18 to 50 minutes, a round's full check 4 to 8. The helpers' notes on which blocks never ran
  are in each file's comment or commit.
- `spline_seek`'s export range (1,156 bytes) is a 48-byte function and
  three loaders merged after it (`spline_load_two_points`, `_looped`,
  `_open`, declared in `spline.h`): those three aren't written, since the
  checker swaps only the export's names.
- `weapon_message` needed a checker rule (below) and its registers set at
  the shell calls: see the file.

Checker changes in these rounds:

6. **The pad feed sat inside the original `pad_update_ports`** (verified):
   a swapped one never reached it and lost the recorded input. The feed
   now goes where scePadRead returns, wherever it was called from.
7. **A return address copied into data** (verified, `weapon_message`):
   `actor_init` copies 256 bytes from a template on its caller's stack,
   past its end into the frames above, so the shell actor's kind data
   holds `weapon_eject_shell`'s saved s0 to s2 and ra. The registers can
   be matched; the ra, an address in the new code, can't. A word holding
   on the original a return address inside a swapped function, and on
   the swapped machine one in the new code after a call to the same
   function, now counts the same; the case's result lists such words
   (in weapon_message's check: only the shells' +0x208).
8. **One more garbage reader** (verified): `actor_joint_world_position`
   hands RwFrameTransform a stack matrix whose pad words it never writes,
   so a joint's frame matrix took whatever an earlier call left there. It
   is in `GARBAGE_READERS` now.

Wrong data found and fixed: `armor_pool_count` and `attach_pool_count`
were declared 0x6000 too low (gp-0x6e54 is 0x41011c); `actor_pool_alloc`
and `attach_pool_alloc` recheck SAME, since the replays never reach their
loops. A helper's split of `PlatformData` moved `enabled` by four bytes
(`platform_message` differed, caught by the round's check; fixed).

## What the helpers found in the tools (fixed)

1. **A tail call between two checked functions** (verified,
   holo_target_update to holo_target_lower) was counted twice by the stack
   scrub and left once: a false DIFFERS. Counted once per return address
   and frame now; the swapped machine watches the new entries too, since a
   batch's new code calls new code.
2. **A call without a prototype compiled silently** and passed float
   arguments wrong (camera_shake): `build.sh` now fails on it.
3. **More stack garbage** (verified): `weapon_eject_shell` hands
   `actor_create` a template on its stack it fills only in part, and
   `actor_create` copies past its end. The dead stack is now cleared on
   entry to each checked function and to the known readers
   (`GARBAGE_READERS`). Two helpers had padded frames to match before
   that; one pad remains needed where `actor_create` copies the caller's
   saved registers (`weapon_eject_shell`'s frame, `ammo_create`).
4. **Function pointers across a batch** (verified): a file storing the
   address of a function another batch file defines got the new copy's
   address (a body's callbacks). References between batch files now go to
   the original's address, as alone.
5. **`Actor` grew past +0x168**, where each kind's own record begins, and
   broke the kind headers. It ends there again; the fields past it that
   any kind's code reads are `ACTOR_...` accessors.

## Traps for whoever writes the rest (in the helpers' brief)

- Ghidra's listing is sometimes wrong for EE float instructions (a
  `div.s` shown as `mov.s`, an `mtc1` as `nop`): compare raw words.
- The original sometimes reads a register its caller left (f30 in
  camera_set_view_window, f23 in weapon_eject_shell, a1 printed by a
  debug_printf with no argument): reproduced with inline asm.
- `debug_printf` formats into a buffer the checker compares.
- Count `lui` constants' digits; count `sq` loops by their end value;
  check delay-slot effects first when a branchy function differs.
- Export "functions" that are jump-table cases or routines merged into a
  neighbour: write the cases in the owner; give a merged routine a name
  and `AT`.

## Open (for a tidy pass; none affects a check)

- Duplicate or conflicting declarations: `path_node_run_actions`
  (player.h, npc.h), `actor_segment_query` (camera_actor.h vs its file),
  `effect_start` (item.h), `voice_over_play` (container.h, timer.h, void
  but returns a handle), `receipt_set` / `keypad_setup` / `message_box_set`
  / `receipt_show` (screen.h's void forms), `model_helper_box_from_clump`
  (item.h), `actor_point_in_facing_cone` (cone.h vs platform.h),
  `anim_hierarchy_record_find` and `anim_find_skin_global_cb` declared
  locally in several animation files. Some headers can't be included
  together because of them.
- Two names for one address: `pad_ports` / `pad_words` 0x34fdc0,
  `growth_table` / `bitmap_slots` 0x3c1060, `fx_emitters` /
  `particle_bursts` 0x462f80, `receipt_matrix` / `ReceiptState`
  0x41e1e0.
- Names that are wrong: `path_point_position` returns the attachment's
  matrix, not a vector (declared `RwV3d *` in several headers);
  `Actor.body_pos` (+0x70) is the matrix's up row; `persist_slot_query`
  sends message 0x5b to one kind; `weapon_beam_suspended` is the scope
  view flag; `player_scope_zoom` holds the guided projectile;
  `anim_clip_special_rate` returns a name; `language_get` and
  `inner_thought_find` return a line count and a line; the
  `CollisionHit` point and normal in collision_trace_ray_surface.c look
  swapped; `ModelGroup`'s base is 0x40 into the 0xc0-byte model record
  (`MODEL_RECORD`, `ModelBox`).
- From the big rounds: `actor_find_target` is declared with `Player *`
  (player.h) and `Creature *` (creature_sight.c) for an `Actor *`;
  `body_pair_push_vector` with `void *` in door.h; three prototypes of
  `shot_smoke_streak` (ammo.h's 4th argument is a pointer);
  `message_box_show` void in screen.h and with 5 arguments in container.h;
  `SparkBurst.life_total` / `life` are the wrong way round;
  `WaterGrid.visible` (+0x98) is the water level, a float; several
  callees declared locally in their caller (`particle_burst_move`,
  `actor_clip_events`, `anim_update`, `path_spline_nearest_on_segment`).
- Not reproduced (unreached paths): `anim_hierarchy_detach` writing
  through an uninitialised pointer when no hierarchy is found;
  `actor_take_damage` with no armour (the original uses the caller's t0);
  `actor_send_message`'s default return (register junk, 0 here).
- The port's notes the helpers found wrong are in their reports; the
  port's owner decides (never copy C there): door_someone_near's final
  test, light_message's link word, anim_find_skin_global_cb's stop rule,
  vec3_bounce_off_plane's argument order, pad_set_*_motor_actuator's
  condition, sound_pause_except_ambience's type byte, the camera stick
  naming (left or right at 0x34ff60).
