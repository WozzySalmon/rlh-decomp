# Coverage map (2026-11-06)

Made by `scripts/coverage_map.py`: every usable savestate (none held out) replayed for 600 updates through the level update (`level_change` 0x1adc70), in 23 s. Per function: `coverage-map.tsv`. A function counts as reached when its first instruction ran in a whole update; the words after its last `jr ra` and delay slot are not counted.

## In short

- **522 of 2701 game functions are reached** (25% of the game code's bytes); 107 of them completely (every instruction, every branch both ways).
- 29146 of 239427 game-code instructions run (12%).
- Reached functions: 29012 of 60577 instructions run (48%), 900 of 5212 branches both ways (17%).

## By size

| Size | Functions | Reached | Fully covered | Instructions run, of the reached |
|---|---|---|---|---|
| under 256 B | 1758 | 314 | 98 | 80% |
| 256 B to 1 KB | 745 | 156 | 9 | 63% |
| over 1 KB | 198 | 52 | 0 | 31% |

## By part (the port's notes)

Cited: the port's Rust code names the function or its address.

| Part | Functions | Reached | Cited by the port | Cited and reached |
|---|---|---|---|---|
| (not in the notes) | 595 | 217 | 593 | 217 |
| engine | 559 | 52 | 17 | 3 |
| gameplay | 1547 | 253 | 194 | 55 |

## The savestates

A savestate taken with a menu, help box or thought up (the front-end mode 0x41045c = 2) replays nearly nothing: `level_change` skips the world while it is 2, and only the front-end, outside the level update, closes it.

| Savestate | Updates | Functions reached | Only this one reaches | Menu up | Stopped |
|---|---|---|---|---|---|
| c0d01a-26-arrival | 600 | 274 | 0 |  |  |
| c0d04a-28-door-11-closed | 600 | 347 | 1 |  |  |
| c0d04a-29-door-11-open | 600 | 362 | 11 |  |  |
| c0d04a-30-before-elevator-door | 600 | 384 | 28 |  |  |
| c0d06a-01-arrival-help-box | 600 | 50 | 0 | yes |  |
| c0d06a-02-arrival-play | 600 | 331 | 1 |  |  |
| c0d06a-03-after-sam-greeting | 600 | 298 | 0 |  |  |
| c0d06a-04-range-lesson-thought | 600 | 50 | 0 | yes |  |
| c0d06a-06-vr-room | 600 | 333 | 1 |  |  |
| c0d06a-07-vr-field-1-down | 600 | 287 | 0 |  |  |
| c0d06a-08-vr-past-field-1 | 600 | 284 | 0 |  |  |
| c0d06a-09-vr-droid-control | 600 | 284 | 0 |  |  |
| c0d06a-11-vr-ladder-corridor | 600 | 331 | 0 |  |  |
| c0d06a-12-vr-keypad-door-open | 600 | 295 | 0 |  |  |
| c0d06a-13-vr-ladder-top | 600 | 279 | 2 |  |  |
| c0d06a-14-vr-rifle-receipt | 600 | 42 | 1 | yes |  |
| c0d06a-15-vr-rifle | 600 | 42 | 0 | yes |  |
| c0d06a-17-vr-first-creature-down | 600 | 42 | 0 | yes |  |
| c0d06a-18-vr-second-wave-down | 600 | 42 | 0 | yes |  |
| c0d06a-19-vr-top-floor | 600 | 296 | 0 |  |  |
| c0d06a-21-vr-session-done | 600 | 312 | 7 |  |  |
| c0d06a-22-range-after-vr-thought | 600 | 51 | 0 | yes |  |
| c0d06a-23-after-range-movie | 600 | 298 | 0 |  |  |
| c0d06a-25-past-the-girl | 600 | 350 | 7 |  |  |
| c1d01a-27-chapter-1 | 600 | 296 | 0 |  |  |
| c1d01a-31-after-chase | 600 | 46 | 0 | yes |  |
| c1d01a-32-door-puzzle | 600 | 46 | 0 | yes |  |
| c1d01a-33-after-crowbar | 600 | 308 | 1 |  |  |
| c1d01a-34-after-struggle | 600 | 301 | 0 |  |  |
| c1d02a-35-robot-lure | 600 | 276 | 0 |  |  |
| c1d02a-36-after-grav-room | 600 | 303 | 0 |  |  |
| c2d03a-37-chapter-2 | 600 | 250 | 5 |  |  |

## Reached, with the most left unrun

| Function | Bytes | Run | Branches both ways | Savestates |
|---|---|---|---|---|
| `camera_track` 0x111908 | 13940 | 436/3485 | 6/228 | 23 |
| `script_run_actions` 0x1c8ab8 | 9276 | 317/2319 | 11/173 | 17 |
| `creature_message` 0x1215d8 | 6300 | 135/1575 | 6/141 | 22 |
| `creature_update` 0x123938 | 5700 | 152/1425 | 5/197 | 22 |
| `npc_message` 0x132c78 | 5260 | 200/1315 | 5/145 | 23 |
| `weapon_message` 0x1492e0 | 4728 | 73/1182 | 2/70 | 8 |
| `player_state_machine` 0x139e10 | 4656 | 112/1164 | 2/112 | 23 |
| `player_message` 0x13f878 | 3896 | 79/974 | 0/95 | 23 |
| `water_ripple_step` 0x1e46d0 | 2596 | 55/649 | 0/27 | 19 |
| `actor_turn` 0x13d570 | 3380 | 287/845 | 2/55 | 23 |
| `body_resolve_contact` 0x1a49f0 | 4084 | 506/1021 | 29/111 | 23 |
| `cnd_combine` 0x1c77c0 | 2036 | 21/509 | 0/168 | 2 |
| `lightning_update` 0x1d3820 | 2760 | 206/690 | 3/32 | 2 |
| `platform_update` 0x1ce150 | 2084 | 43/521 | 0/31 | 13 |
| `sparks_update` 0x1c4df0 | 1908 | 33/477 | 1/8 | 23 |
| `body_pair_push_vector` 0x1a3f60 | 2704 | 238/676 | 6/41 | 4 |
| `fire_update` 0x1b0718 | 2100 | 180/525 | 5/40 | 2 |
| `npc_state_oneshot` 0x135d8c | 1428 | 34/357 | 2/37 | 17 |
| `water_update` 0x1e57d8 | 1968 | 174/492 | 5/42 | 19 |
| `collision_segment_box_entry` 0x1a81e8 | 4620 | 847/1155 | 30/92 | 22 |
| `automap_floor_for_player` 0x164358 | 1372 | 43/343 | 1/23 | 32 |
| `scene_mgr_update` 0x141560 | 1320 | 34/330 | 0/35 | 8 |
| `camera_update` 0x1151e0 | 1420 | 68/355 | 2/34 | 23 |
| `player_aim_and_fire` 0x13e650 | 1652 | 144/413 | 1/72 | 21 |
| `sound_positional_falloff` 0x15ce90 | 2668 | 401/667 | 17/55 | 24 |

## Cited by the port, never reached (the largest 40)

What the level-update replays can't test: called from outside the level update (the main loop, the camera, rendering, menus, loading), or by play the savestates don't hold (shooting, a fight, a door).

| Function | Bytes | Part | Note (the port's, mostly inferred) |
|---|---|---|---|
| `strings_table_init` 0x1d95b0 | 20056 | engine | Static constructor (5014 instructions, no calls) that fills the string pointer tables, the goal tables at 0x3b |
| `model_group_load` 0x1bec18 | 7640 |  |  |
| `creature_on_hit` 0x11f6a8 | 7152 |  |  |
| `beam_update_all` 0x1c5a28 | 4444 | engine | Per-tick update of the beam slots at 0x38c4c0 (800 bytes each): ages them, scrolls texture phase, fades alpha  |
| `creature_sight` 0x118228 | 4324 |  |  |
| `fx_static_node_render` 0x181e10 | 3892 | engine | Pipeline node callback for growth materials: updates GS texture and blend state from the material's texture an |
| `creature_type_records_init` 0x125140 | 3580 |  |  |
| `actor_draw` 0x18eb30 | 3468 |  |  |
| `water_grid_create` 0x1e32d0 | 3352 |  |  |
| `player_on_hit` 0x13ecc8 | 2992 |  |  |
| `ammo_detonate` 0x14aa88 | 2752 |  |  |
| `emitter_spawn` 0x17e4f8 | 2696 |  |  |
| `weapon_area_fire` 0x147000 | 2528 | gameplay | Fires a weapon's area or cone attack: queries actors in range, tests lines of sight, applies hits, decals and  |
| `player_lockon_move` 0x13b368 | 2520 |  |  |
| `weapon_spawn_projectile` 0x148558 | 2488 |  |  |
| `weapon_grip_table_init` 0x140850 | 2440 | gameplay | Static constructor that fills the weapon grip fallback table (0x2b85d0, 0x20 bytes per type 0x11f-0x131: angle |
| `water_contact` 0x1e5f88 | 2372 |  |  |
| `ammo_message` 0x14eb30 | 2328 | gameplay | Message handler for ammo and projectile items: handles pickup, use, throw, placement, detonation and effects,  |
| `level_world_load` 0x1eaa10 | 2292 |  |  |
| `player_fire_shot` 0x13c6b0 | 2252 |  |  |
| `ammo_update` 0x14ddb0 | 2152 |  |  |
| `water_surface_rebuild` 0x1e2a70 | 2140 |  |  |
| `shadow_draw_projected` 0x153ca8 | 2088 |  |  |
| `shot_smoke_streak` 0x1df3f8 | 2048 |  |  |
| `level_data_load` 0x1ea250 | 1980 |  |  |
| `inv_weapons_draw` 0x176aa8 | 1936 |  |  |
| `screen06_draw` 0x16dbb8 | 1900 |  |  |
| `actor_spawn_gib_burst` 0x18d850 | 1780 | gameplay | Plays the hit sound (0xbb) and spawns N pairs of gibs (one large, one small) from random bones of a creature,  |
| `ammo_move_straight` 0x14d068 | 1776 |  |  |
| `hud_minigame_draw` 0x16f5b8 | 1724 |  |  |
| `screen22_draw` 0x1667c0 | 1688 |  |  |
| `matrix_multiply` 0x1b8238 | 1672 | gameplay | Multiplies two 4x4 affine matrices (rotation and translation) into a destination that may alias either source. |
| `creature_death_blast` 0x11f028 | 1660 |  |  |
| `weapon_shot_trail` 0x146230 | 1656 |  |  |
| `inv_info_draw` 0x178820 | 1652 |  |  |
| `weapon_projectile_first_update` 0x14d758 | 1624 | gameplay | On a projectile's first update, sets up its streak or trail (types 0x78, 0x85 and others), picks a nearest tar |
| `impact_sparks` 0x1c43f0 | 1600 |  |  |
| `inv_items_draw` 0x176210 | 1584 |  |  |
| `fx_static_node_instance` 0x1817e0 | 1584 | engine | Pipeline node callback for growth materials: advances the scroll offsets (wrapping at 4.0), applies world ligh |
| `spawn_closest_spawn` 0x104228 | 1532 |  |  |
