# Coverage map (2026-11-06)

Made by `scripts/coverage_map.py`: every usable savestate (none held out) and every playthrough snapshot (`RUN/NAME`, pressing the player's recorded input) replayed for 600 updates through the level update (`level_change` 0x1adc70), in 99 s. Per function: `coverage-map.tsv`. A function counts as reached when its first instruction ran in a whole update; the words after its last `jr ra` and delay slot are not counted.

## In short

- **1092 of 2701 game functions are reached** (44% of the game code's bytes); 333 of them completely (every instruction, every branch both ways).
- 74323 of 239427 game-code instructions run (31%).
- Reached functions: 74168 of 106086 instructions run (70%), 2878 of 8381 branches both ways (34%).

## By size

| Size | Functions | Reached | Fully covered | Instructions run, of the reached |
|---|---|---|---|---|
| under 256 B | 1758 | 701 | 304 | 89% |
| 256 B to 1 KB | 745 | 300 | 28 | 76% |
| over 1 KB | 198 | 91 | 1 | 59% |

## By part (the port's notes)

Cited: the port's Rust code names the function or its address.

| Part | Functions | Reached | Cited by the port | Cited and reached |
|---|---|---|---|---|
| (not in the notes) | 595 | 405 | 593 | 405 |
| engine | 559 | 95 | 17 | 5 |
| gameplay | 1547 | 592 | 194 | 137 |

## The savestates

A savestate taken with a menu, help box or thought up (the front-end mode 0x41045c = 2) replays nearly nothing: `level_change` skips the world while it is 2, and only the front-end, outside the level update, closes it. A playthrough's replay closes a menu its update opened where the PS2's trace shows it closed (Menus closed: `replay_trace.Input.follow`); a savestate's replay without recorded input ends where a menu opens (Stopped: paused).

| Savestate | Updates | Functions reached | Only this one reaches | Menu up | Menus closed | Stopped |
|---|---|---|---|---|---|---|
| c0d01a-26-arrival | 600 | 274 | 0 |  |  |  |
| c0d04a-28-door-11-closed | 600 | 347 | 0 |  |  |  |
| c0d04a-29-door-11-open | 600 | 362 | 0 |  |  |  |
| c0d04a-30-before-elevator-door | 600 | 384 | 0 |  |  |  |
| c0d06a-01-arrival-help-box | 600 | 50 | 0 | yes |  |  |
| c0d06a-02-arrival-play | 600 | 331 | 0 |  |  |  |
| c0d06a-03-after-sam-greeting | 600 | 298 | 0 |  |  |  |
| c0d06a-04-range-lesson-thought | 600 | 50 | 0 | yes |  |  |
| c0d06a-06-vr-room | 600 | 333 | 0 |  |  |  |
| c0d06a-07-vr-field-1-down | 600 | 287 | 0 |  |  |  |
| c0d06a-08-vr-past-field-1 | 600 | 284 | 0 |  |  |  |
| c0d06a-09-vr-droid-control | 600 | 284 | 0 |  |  |  |
| c0d06a-11-vr-ladder-corridor | 600 | 331 | 0 |  |  |  |
| c0d06a-12-vr-keypad-door-open | 600 | 295 | 0 |  |  |  |
| c0d06a-13-vr-ladder-top | 600 | 279 | 0 |  |  |  |
| c0d06a-14-vr-rifle-receipt | 600 | 42 | 0 | yes |  |  |
| c0d06a-15-vr-rifle | 600 | 42 | 0 | yes |  |  |
| c0d06a-17-vr-first-creature-down | 600 | 42 | 0 | yes |  |  |
| c0d06a-18-vr-second-wave-down | 600 | 42 | 0 | yes |  |  |
| c0d06a-19-vr-top-floor | 600 | 296 | 0 |  |  |  |
| c0d06a-21-vr-session-done | 600 | 312 | 0 |  |  |  |
| c0d06a-22-range-after-vr-thought | 600 | 51 | 0 | yes |  |  |
| c0d06a-23-after-range-movie | 600 | 298 | 0 |  |  |  |
| c0d06a-25-past-the-girl | 600 | 350 | 0 |  |  |  |
| c1d01a-27-chapter-1 | 600 | 296 | 0 |  |  |  |
| c1d01a-31-after-chase | 600 | 46 | 0 | yes |  |  |
| c1d01a-32-door-puzzle | 600 | 46 | 0 | yes |  |  |
| c1d01a-33-after-crowbar | 600 | 308 | 0 |  |  |  |
| c1d01a-34-after-struggle | 600 | 301 | 0 |  |  |  |
| c1d02a-35-robot-lure | 600 | 276 | 0 |  |  |  |
| c1d02a-36-after-grav-room | 600 | 303 | 0 |  |  |  |
| c2d03a-37-chapter-2 | 600 | 250 | 0 |  |  |  |
| playthrough-20261106-093447/u0000302-74 | 299 | 68 | 0 |  |  | address 0x10000500 outside RAM |
| playthrough-20261106-093447/u0000603-74 | 600 | 74 | 2 |  |  |  |
| playthrough-20261106-093447/u0000930-0 | 600 | 283 | 14 |  |  |  |
| playthrough-20261106-093447/u0001402-C0D04a | 600 | 290 | 0 |  |  |  |
| playthrough-20261106-093447/u0002288-C0D04a | 600 | 261 | 0 |  |  |  |
| playthrough-20261106-093447/u0003188-C0D04a | 600 | 261 | 0 |  |  |  |
| playthrough-20261106-093447/u0004088-C0D04a | 600 | 261 | 0 |  |  |  |
| playthrough-20261106-093447/u0004988-C0D04a | 600 | 400 | 1 |  | 83 |  |
| playthrough-20261106-093447/u0005644-C0D04a | 600 | 381 | 0 |  | 2 |  |
| playthrough-20261106-093447/u0006157-C0D04a | 600 | 525 | 0 |  | 1 |  |
| playthrough-20261106-093447/u0006898-C0D04a | 600 | 279 | 0 |  |  |  |
| playthrough-20261106-093447/u0007798-C0D04a | 600 | 576 | 0 |  | 4 |  |
| playthrough-20261106-093447/u0008568-C0D04a | 600 | 464 | 0 |  |  |  |
| playthrough-20261106-093447/u0008970-C0D06a | 600 | 424 | 2 | yes | 1 |  |
| playthrough-20261106-093447/u0009769-C0D06a | 600 | 276 | 0 |  |  |  |
| playthrough-20261106-093447/u0010436-C0D06a | 600 | 445 | 0 |  | 2 |  |
| playthrough-20261106-093447/u0011134-C0D06a | 600 | 440 | 0 |  | 1 |  |
| playthrough-20261106-093447/u0011895-C0D06a | 600 | 629 | 7 |  | 1 |  |
| playthrough-20261106-093447/u0012695-C0D06a | 600 | 52 | 0 |  |  |  |
| playthrough-20261106-093447/u0013459-C0D06a | 600 | 509 | 2 |  |  |  |
| playthrough-20261106-093447/u0014275-C0D06a | 600 | 345 | 0 |  |  |  |
| playthrough-20261106-093447/u0015174-C0D06a | 600 | 448 | 0 |  | 1 |  |
| playthrough-20261106-093447/u0015785-C0D06a | 600 | 423 | 1 |  |  |  |
| playthrough-20261106-093447/u0016010-C0D01a | 600 | 341 | 2 |  |  |  |
| playthrough-20261106-093447/u0016317-C0D01a | 600 | 58 | 0 |  |  |  |
| playthrough-20261106-093447/u0016318-C1D01a | 600 | 399 | 0 |  |  |  |
| playthrough-20261106-093447/u0017069-C1D01a | 493 | 439 | 13 |  |  | step limit |
| playthrough-20261106-093447/u0017854-C1D01a | 600 | 672 | 4 |  |  |  |
| playthrough-20261106-093447/u0018736-C1D01a | 600 | 396 | 0 |  |  |  |
| playthrough-20261106-093447/u0019522-C1D01a | 600 | 291 | 0 |  |  |  |
| playthrough-20261106-093447/u0020198-C1D01a | 600 | 588 | 0 |  |  |  |
| playthrough-20261106-093447/u0021098-C1D01a | 600 | 510 | 0 |  | 2 |  |
| playthrough-20261106-093447/u0021959-C1D01a | 600 | 572 | 0 |  | 164 |  |
| playthrough-20261106-093447/u0022397-C1D01a | 600 | 523 | 0 |  | 1 |  |
| playthrough-20261106-093447/u0023282-C1D01a | 600 | 469 | 0 |  | 1 |  |
| playthrough-20261106-093447/u0024166-C1D01a | 600 | 502 | 0 |  | 1 |  |
| playthrough-20261106-093447/u0024485-C1D01a | 600 | 584 | 0 |  |  |  |
| playthrough-20261106-093447/u0025385-C1D01a | 600 | 448 | 0 |  | 1 |  |
| playthrough-20261106-093447/u0025529-C1D01a | 594 | 431 | 0 |  |  | step limit |
| playthrough-20261106-093447/u0026429-C1D01a | 600 | 561 | 0 |  |  |  |
| playthrough-20261106-093447/u0027328-C1D01a | 600 | 419 | 7 |  |  |  |
| playthrough-20261106-093447/u0028228-C1D01a | 600 | 327 | 0 |  |  |  |
| playthrough-20261106-093447/u0028736-C1D01a | 143 | 413 | 0 |  | 100 | step limit |
| playthrough-20261106-093447/u0028781-C1D01a | 600 | 485 | 1 |  | 1 |  |
| playthrough-20261106-093447/u0029656-C1D01a | 600 | 292 | 0 |  |  |  |
| playthrough-20261106-093447/u0030556-C1D01a | 600 | 415 | 0 |  |  |  |
| playthrough-20261106-093447/u0031456-C1D01a | 600 | 376 | 0 |  |  |  |
| playthrough-20261106-093447/u0031767-C1D02a | 600 | 636 | 1 |  | 1 |  |
| playthrough-20261106-093447/u0032635-C1D02a | 600 | 673 | 1 |  | 352 |  |
| playthrough-20261106-093447/u0032997-C1D02a | 600 | 712 | 1 |  | 2 |  |
| playthrough-20261106-093447/u0033508-C1D02a | 600 | 550 | 0 |  | 1 |  |
| playthrough-20261106-093447/u0034364-C1D02a | 600 | 515 | 1 |  | 306 |  |
| playthrough-20261106-093447/u0034670-C1D02a | 600 | 527 | 0 |  |  |  |
| playthrough-20261106-093447/u0035496-C1D02a | 600 | 572 | 0 |  |  |  |
| playthrough-20261106-093447/u0036394-C1D02a | 600 | 386 | 0 |  |  |  |
| playthrough-20261106-093447/u0037294-C1D02a | 600 | 569 | 0 |  | 1 |  |
| playthrough-20261106-093447/u0038120-C1D02a | 600 | 618 | 6 |  |  |  |
| playthrough-20261106-093447/u0038984-C1D02a | 600 | 551 | 0 |  | 294 |  |
| playthrough-20261106-093447/u0039571-C1D02a | 600 | 548 | 13 |  | 453 |  |
| playthrough-20261106-093447/u0040270-C1D02a | 600 | 439 | 4 |  |  |  |
| playthrough-20261106-093447/u0041170-C1D02a | 600 | 545 | 0 |  | 1 |  |
| playthrough-20261106-093447/u0042043-C1D02a | 600 | 400 | 0 |  | 1 |  |
| playthrough-20261106-093447/u0042443-C1D02a | 600 | 578 | 0 |  |  |  |
| playthrough-20261106-093447/u0043326-C1D02a | 600 | 647 | 42 |  | 1 |  |
| playthrough-20261106-093447/u0044210-C1D02a | 600 | 572 | 0 |  | 314 |  |
| playthrough-20261106-093447/u0044505-C1D02a | 600 | 542 | 2 |  | 589 |  |
| playthrough-20261106-093447/u0044517-C1D02a | 149 | 413 | 0 |  | 69 | step limit |
| playthrough-20261106-093447/u0045890-C1D02a | 600 | 560 | 0 |  |  |  |
| playthrough-20261106-093447/u0046648-C1D02a | 499 | 478 | 0 |  | 356 | step limit |
| playthrough-20261106-093447/u0047363-C1D02a | 600 | 595 | 0 |  |  |  |
| playthrough-20261106-093447/u0048247-C1D02a | 600 | 619 | 0 |  |  |  |
| playthrough-20261106-093447/u0048946-C1D02a | 600 | 598 | 0 |  |  |  |
| playthrough-20261106-093447/u0049846-C1D02a | 600 | 296 | 0 |  |  |  |
| playthrough-20261106-093447/u0049991-C2D03a | 600 | 351 | 0 |  | 1 |  |
| playthrough-20261106-093447/u0050874-C2D03a | 600 | 252 | 0 |  |  |  |
| playthrough-20261106-093447/u0051774-C2D03a | 600 | 342 | 0 |  |  |  |
| playthrough-20261106-093447/u0052674-C2D03a | 600 | 271 | 0 |  |  |  |

## Reached, with the most left unrun

| Function | Bytes | Run | Branches both ways | Savestates |
|---|---|---|---|---|
| `camera_track` 0x111908 | 13940 | 1656/3485 | 65/228 | 96 |
| `script_run_actions` 0x1c8ab8 | 9276 | 1073/2319 | 32/173 | 84 |
| `creature_on_hit` 0x11f6a8 | 7152 | 801/1788 | 54/172 | 12 |
| `creature_message` 0x1215d8 | 6300 | 747/1575 | 27/141 | 94 |
| `creature_update` 0x123938 | 5700 | 624/1425 | 49/197 | 94 |
| `npc_message` 0x132c78 | 5260 | 561/1315 | 13/145 | 95 |
| `weapon_message` 0x1492e0 | 4728 | 478/1182 | 15/70 | 63 |
| `platform_update` 0x1ce150 | 2084 | 43/521 | 0/31 | 22 |
| `ammo_detonate` 0x14aa88 | 2752 | 232/688 | 2/31 | 2 |
| `explosion_update` 0x1d5f90 | 2268 | 119/567 | 3/21 | 3 |
| `ammo_message` 0x14eb30 | 2328 | 135/582 | 3/62 | 2 |
| `player_message` 0x13f878 | 3896 | 532/974 | 24/95 | 96 |
| `cnd_combine` 0x1c77c0 | 2036 | 79/509 | 5/168 | 18 |
| `player_state_machine` 0x139e10 | 4656 | 735/1164 | 40/112 | 96 |
| `body_pair_push_vector` 0x1a3f60 | 2704 | 253/676 | 9/41 | 53 |
| `creature_sight` 0x118228 | 4324 | 662/1081 | 43/125 | 17 |
| `creature_death_spawn` 0x11e560 | 1748 | 29/437 | 0/19 | 1 |
| `card_list_save_dirs` 0x1af178 | 1672 | 31/418 | 0/18 | 1 |
| `lightning_update` 0x1d3820 | 2760 | 325/690 | 10/32 | 28 |
| `ammo_update` 0x14ddb0 | 2152 | 180/538 | 7/58 | 2 |
| `weapon_shot_trail` 0x146230 | 1656 | 94/414 | 0/14 | 23 |
| `npc_state_oneshot` 0x135d8c | 1428 | 49/357 | 3/37 | 40 |
| `player_on_hit` 0x13ecc8 | 2992 | 440/748 | 15/64 | 12 |
| `automap_floor_for_player` 0x164358 | 1372 | 43/343 | 1/23 | 106 |
| `weapon_spawn_projectile` 0x148558 | 2488 | 333/622 | 7/43 | 2 |

## Cited by the port, never reached (the largest 40)

What the level-update replays can't test: called from outside the level update (the main loop, the camera, rendering, menus, loading), or by play the savestates don't hold (shooting, a fight, a door).

| Function | Bytes | Part | Note (the port's, mostly inferred) |
|---|---|---|---|
| `strings_table_init` 0x1d95b0 | 20056 | engine | Static constructor (5014 instructions, no calls) that fills the string pointer tables, the goal tables at 0x3b |
| `model_group_load` 0x1bec18 | 7640 |  |  |
| `beam_update_all` 0x1c5a28 | 4444 | engine | Per-tick update of the beam slots at 0x38c4c0 (800 bytes each): ages them, scrolls texture phase, fades alpha  |
| `fx_static_node_render` 0x181e10 | 3892 | engine | Pipeline node callback for growth materials: updates GS texture and blend state from the material's texture an |
| `creature_type_records_init` 0x125140 | 3580 |  |  |
| `actor_draw` 0x18eb30 | 3468 |  |  |
| `water_grid_create` 0x1e32d0 | 3352 |  |  |
| `emitter_spawn` 0x17e4f8 | 2696 |  |  |
| `weapon_area_fire` 0x147000 | 2528 | gameplay | Fires a weapon's area or cone attack: queries actors in range, tests lines of sight, applies hits, decals and  |
| `weapon_grip_table_init` 0x140850 | 2440 | gameplay | Static constructor that fills the weapon grip fallback table (0x2b85d0, 0x20 bytes per type 0x11f-0x131: angle |
| `level_world_load` 0x1eaa10 | 2292 |  |  |
| `player_fire_shot` 0x13c6b0 | 2252 |  |  |
| `shadow_draw_projected` 0x153ca8 | 2088 |  |  |
| `level_data_load` 0x1ea250 | 1980 |  |  |
| `inv_weapons_draw` 0x176aa8 | 1936 |  |  |
| `screen06_draw` 0x16dbb8 | 1900 |  |  |
| `actor_spawn_gib_burst` 0x18d850 | 1780 | gameplay | Plays the hit sound (0xbb) and spawns N pairs of gibs (one large, one small) from random bones of a creature,  |
| `hud_minigame_draw` 0x16f5b8 | 1724 |  |  |
| `screen22_draw` 0x1667c0 | 1688 |  |  |
| `creature_death_blast` 0x11f028 | 1660 |  |  |
| `inv_info_draw` 0x178820 | 1652 |  |  |
| `inv_items_draw` 0x176210 | 1584 |  |  |
| `fx_static_node_instance` 0x1817e0 | 1584 | engine | Pipeline node callback for growth materials: advances the scroll offsets (wrapping at 4.0), applies world ligh |
| `water_init` 0x1e5260 | 1400 |  |  |
| `model_create_mesh_clump` 0x1c2000 | 1392 | gameplay | Builds a new clump with one geometry and material for runtime meshes (water sheets, door panels, iris doors),  |
| `flashes_draw` 0x1bdf30 | 1332 |  |  |
| `inv_combine_input` 0x1778c8 | 1248 |  |  |
| `actor_select_lights` 0x129618 | 1208 |  |  |
| `fx_quads_update` 0x1dfe10 | 1192 |  |  |
| `shadow_draw_blob` 0x154530 | 1152 |  |  |
| `text_layout_lines` 0x1b1668 | 1096 |  |  |
| `shadow_project_onto_world` 0x154c20 | 1072 |  |  |
| `platform_keep_inside` 0x1ce978 | 1072 |  |  |
| `flash_quad_draw` 0x1bdb00 | 1068 |  |  |
| `sound_load_bank` 0x15f6e8 | 1060 |  |  |
| `ambience_for_actor` 0x128b28 | 1056 |  |  |
| `ingame_menu_text_init` 0x16b700 | 1056 |  |  |
| `item_draw_viewer` 0x126c48 | 1052 |  |  |
| `actor_light_slot_setup` 0x129218 | 1024 |  |  |
| `screen04_draw` 0x16cde8 | 984 |  |  |
