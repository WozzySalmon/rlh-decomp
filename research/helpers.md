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

## Tidy pass (2026-11-07)

The owner asked for the tidy next. Every header now builds with every
other, every file builds with all of them first, no src file declares a
game or library function itself, and no function is declared twice.
Structs that describe game data are in headers; stack-frame layouts and
small helper types stay in their files, commented. The wrong names above
are fixed (fields and globals renamed; export names keep their names and
got corrected comments), and each of the four doubly named addresses has
one name and one layout.

**Built code unchanged.** `scripts/linkhash.py` (new) builds and links each
file as the checker does and hashes the bytes, names resolved to
addresses: every step was kept only when every file hashed the same.
Three files changed on purpose (a call's argument order, a callee now
void, as the original): `ammo_move_straight`, `anim_update` and
`trigger_test`, rechecked SAME over the 109 cases. Scripts did 260 of the
moves (a declaration a header already gave, an include for it, a header
by the function's name); three Sonnet helpers did the rest by area, two
steps each, in about 40 minutes.

## The owner's new play, a faster checker, the draw pass (2026-11-07)

**New play.** The owner recorded chapters 2 to 6 (two runs; the replay
cases went from 147 to 395). It reached 177 more game functions (1,092 to
1,269) and more of 228 older ones; instruction coverage 31% to 41%. Helpers
wrote the new ones (176 files), and 36 files that had been unreached
became SAME at 600 updates.

**Faster checker.** The interpreter is now this repository's copy
(`scripts/r5900/`, from the port's commit c94c31cb). The stack scrub runs
inside it (a bitmap of hooked addresses; only the stack written since the
last scrub is zeroed), watches and stubs are found by binary search, and
the RAM is compared with one memcmp. With 600 functions swapped a 60-update
case takes 2.1 s (it took 58). Checked equal, update by update, against the
Python scrub on 5 cases. One batch of all 1,267 files over 395 cases at 600
updates takes about 20 minutes when nothing differs.

**Sixteen that differed on the new play,** all fixed. Eleven were real:
float literals (`actor_tick_timers`, `creature_look_around`,
`prop_start_turn`, 0.333 in `ammo_detonate` and `creature_death_blast`),
`actor_model_center` reading +0x10 for +0x14, `weapon_update` clearing two
bits for one, `creature_delete` setting the live count instead of
decrementing it, `npc_update`'s state 33 test inverted, and frame sizes or
saved registers that actor_init's stack copy shows (`npc_state_shoot`,
`weapon_spawn_projectile`, `weapon_message`, `ammo_detonate`). Five
(`player_upper_update`, `player_state_machine`, `actor_send_message`,
`script_run_actions`, `triggers_update_all`) were the checker's: library
code saves sp, and actor_init copies it into an actor, so a stack address
differs by the frames' size difference. A word that holds a stack address
on both machines now counts the same (`return_addresses_alike`). Then all
1,264 reached files SAME over the 395 cases at 600 updates, 3 unreached.

**The draw pass** (the default from 2026-11-08; `SWAP_DRAW=0` turns it off). After each `level_change` the checker
runs `frame_draw_world`, as `game_main_tick` does. For that the
interpreter maps the EE's registers, the GS's privileged registers and the
scratchpad as memory; a DMA transfer finishes as soon as it starts (STR
clears, D_STAT's bit sets, a chain reads as ended), and RenderWare's DMAC
and vblank handlers run where it waits (`interrupts`), on their own stack.
PEXEW and PPACW were added. A transfer a savestate caught in flight
finishes as the replay starts. The disc reads the game streams sections
with are served from the ISO (`scripts/disc.py`; the PS2's file records
match byte for byte). Where a draw pass still stops (10 cases, mostly an
exhausted packet pool, cause open), the RAM goes back to how the update
left it and the case goes on without drawing.

- The coverage map with drawing: **1,510 functions reached**, against
  1,269; none lost. **242 newly reached, none written yet** (about 114 KB),
  and 65 written ones run deeper. Two cases run fewer updates than without
  drawing (the game takes another course: a death whose continue screen
  waits on the sound IOP, and a script reading a bad pointer).
- The full check with drawing found five that differ. `mem_layer_push` and
  `mem_layer_pop` return the layer's bytes in use (the C returned
  nothing; a draw-pass caller reads it). `creature_cover_shoot` tested
  +0x24 for the blocker's kind at +0x20. `creature_fire` and
  `creature_message` had other frames than the original's (256 and 272
  bytes), shown by actor_init's copy into a shot.

## Open (none affects a check)

- `ModelGroup` and `ModelBox` stay as views at 0x365100 and 0x3650e0 of
  the one `ModelRecord` at 0x3650c0: reaching their fields through the
  record changes the address constants in 11 files (listed in the
  helper's report: actor_change_model, actor_joint_world_matrix,
  actor_joint_world_position, actor_size_from_model,
  anim_bind_clip_hierarchy, anim_model_instance, anim_set_clip,
  anim_update, automap_explore, automap_open, model_instance_free), which
  would then need rechecking.
- Two files call a callee through a void-typed pointer, and one calls
  `anim_lip_sync` with one argument less, because the original drops
  the result or passes nothing (`anim_clip_end_cb`,
  `anim_find_frame_by_id`, `creature_message`; commented there).
- `persist_slot_query`'s comment (message 0x5b to one kind) is from a
  helper's reading, not rechecked in the disassembly.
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
