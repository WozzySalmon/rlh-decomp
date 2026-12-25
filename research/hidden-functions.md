# Functions with no C (found 2026-11-18)

The writing run counted the functions of the Ghidra export, so "every function has C" (2026-11-13) left out the
routines the export folds into another function's range. Most are small callbacks the game hands to RenderWare's
iterators or to a sort; the headers only gave their addresses (`AT(...)`), and no file wrote them.

The table below lists them: the address, the name (the header's, or "(unnamed)" for code nothing in the
game calls or jumps to directly: dead code or reached through a data table), the size in words, the export
function whose range holds it and that function's file. Library routines (the soft-float `dp*`/`fp*` helpers,
RenderWare's callbacks, `RtPNGImageRead`, `realloc`) are left out: they stay as they are.

How one is written (pilot: `model_first_atomic_cb`, 0000a169): its C goes in the holding function's file, right
after that function; its header prototype takes `AT_FN(address)` (include/rlh.h) instead of `AT(address)`; then
`match_check.py` compares it word for word as part of the holding function's range, and other files' calls to it
are checked against the address. Found with `match_check.py`'s "the export's range runs N words further" lines
(MATCH files only; a non-matching holder's range is not reported, so the AT-declared names are the rest).

Where the original has dead words between the holder and the routine (model_group_measure has an unreachable
`lwc1` before model_scale_atomic_cb), `match_check.py` compares the routine on its own at its AT_FN address, and the
holder up to the routine's start; the dead words stay "not compared" (2026-11-18).

| address | name | words | inside the range of | holder file | holder | status |
|---|---|---|---|---|---|---|
| 0x100160 | intro_nothing | 2 | intro_skip | src/intro_skip.c | match | C, MATCH (7353f16d) |
| 0x106218 | bfg_beam_update | 134 | bfg_charge | src/bfg_charge.c | match | C, MATCH |
| 0x12bcc0 | scout_pod_destroy | 11 | scout_pod_grow | src/scout_pod_grow.c | match | C, MATCH |
| 0x149ec0 | ammo_defaults_117 and 18 more (one per projectile type, to ammo_defaults_112 at 0x14a540) | 422 | weapon_message | src/weapon_message.c | replays | C, MATCH (all 19, compared at their own addresses; ammo_defaults, their switch, now MATCH too) |
| 0x1501b0 | matanim_slot_construct | 7 | matanim_stream_read_bytes | src/matanim_stream_read_bytes.c | match | C, MATCH |
| 0x1501d0 | matanim_slot_destruct | 12 | matanim_stream_read_bytes | src/matanim_stream_read_bytes.c | match | C, MATCH |
| 0x157e98 | pad_state_snapshot_copy | 61 | pad_state_snapshot_save | src/pad_state_snapshot_save.c | match | C, MATCH (2026-12-25) |
| 0x15a2b0 | rw_file_flush_stub | 2 | rw_file_eof | src/rw_file_eof.c | match | C, MATCH (7353f16d) |
| 0x15a608 | sound_rpc_done | 2 | sound_rpc_init | src/sound_rpc_init.c | match | C, MATCH |
| 0x160968 | sound_handle_get_param | 62 | sound_handle_set_param | src/sound_handle_set_param.c | match | C, MATCH (nothing calls it) |
| 0x160984 | (not a function) | 0 | sound_handle_set_param | src/sound_handle_set_param.c | match | a branch target inside sound_handle_get_param |
| 0x1609e8 | (not a function) | 0 | sound_handle_set_param | src/sound_handle_set_param.c | match | a branch target inside sound_handle_get_param |
| 0x163d98 | movie_mpeg_error_callback | 2 | movie_decode_loop | src/movie_decode_loop.c | match | C, MATCH (7353f16d) |
| 0x1650c8 | automap_mesh_count | 5 | automap_paint_vertices | src/automap_paint_vertices.c | match | C, MATCH |
| 0x1651c8 | automap_free_item | 6 | automap_free_sections | src/automap_free_sections.c | match | C, MATCH (7353f16d) |
| 0x1651d0 | automap_free_item_labels | 4 | automap_free_sections | src/automap_free_sections.c | match | C, MATCH (7353f16d) |
| 0x1651d8 | automap_free_item_none | 2 | automap_free_sections | src/automap_free_sections.c | match | C, MATCH (7353f16d) |
| 0x1651e0 | automap_state_compare | 5 | automap_free_sections | src/automap_free_sections.c | match | C, MATCH (7353f16d) |
| 0x165218 | automap_lock_compare | 14 | automap_name_empty | src/automap_name_empty.c | match | C, MATCH (7353f16d) |
| 0x169cb0 | menu_model_add_material_cb | 19 | death_banner_statics_init | src/death_banner_statics_init.c | match | C, MATCH |
| 0x16b6f8 | ingame_menu_nothing | 2 | ingame_menu_models_init | src/ingame_menu_models_init.c | unchecked | C, unchecked (its holder does not match yet) |
| 0x1709b0 | model_nth_atomic_cb | 18 | movie_finish_trigger | src/movie_finish_trigger.c | match | C, MATCH |
| 0x1709e8 | (not a function) | 0 | movie_finish_trigger | src/movie_finish_trigger.c | match | a branch target inside model_nth_atomic_cb |
| 0x1804d0 | fx_material_plugin_dtor | 2 | fx_material_plugin_ctor | src/fx_material_plugin_ctor.c | match | C, MATCH (7353f16d) |
| 0x183618 | static_node_instance | 27 | static_bridge | src/static_bridge.c | match | C, MATCH (already written there as a static function under another name; renamed) |
| 0x19af88 | anim_step_walk_cb | 11 | anim_step_run_rate | src/anim_step_run_rate.c | match | C, MATCH |
| 0x19b3d8 | anim_upper_blend | 40 | anim_crossfade_apply | src/anim_crossfade_apply.c | match | C, MATCH |
| 0x19c7c8 | anim_frame_stop_named_cb | 22 | anim_frame_pose_to_keys_cb | src/anim_frame_pose_to_keys_cb.c | match | C, MATCH |
| 0x1a0720 | aim_trace_distance_cb | 8 | camera_set_shake_enabled | src/camera_set_shake_enabled.c | match | C, MATCH |
| 0x1a1648 | (unnamed: a CRLHMemCard method) | 372 | card_get_status_flags_cached | src/card_get_status_flags_cached.c | match | no C (left for the owner's big-model run: see below; 2 dead words before it, from 0x1a1640) |
| 0x1a2958 | cmemcard_type_info | 15 | card_create_and_write_file | src/card_create_and_write_file.c | match | C, MATCH (24 dead words before it, from 0x1a28f8) |
| 0x1a2ae0 | line_any_hit_cb | 4 | body_radius | src/body_radius.c | match | C, MATCH |
| 0x1a2b88 | line_steep_hit_cb | 12 | collision_line_hits_world | src/collision_line_hits_world.c | match | C, MATCH |
| 0x1a2ea8 | (not hidden) | 97 | collision_world_triangle_walls | src/collision_world_triangle_walls.c | match | the export names it collision_world_triangle_walls, which has C and matches; sweep_world_triangle_cb was a second name for it |
| 0x1a79e0 | line_clear_hit_cb | 20 | collision_update | src/collision_update.c | match | C, MATCH |
| 0x1a7ab0 | line_nearest_hit_cb | 8 | collision_line_clear | src/collision_line_clear.c | match | C, MATCH |
| 0x1ad7e8 | cheat_clear_presses | 3 | cheat_reset | src/cheat_reset.c | match | C, MATCH |
| 0x1ad9a8 | sound_error_ignore | 2 | frame_draw_world | src/frame_draw_world.c | match | C, MATCH (7353f16d) |
| 0x1b0168 | crlhmemcard_type_info | 20 | card_latest_save | src/card_latest_save.c | match | C, MATCH (2 dead words before it, from 0x1b0160) |
| 0x1b7088 | world_segment_hit_cb | 12 | loading_image_default_init | src/loading_image_default_init.c | match | C, MATCH |
| 0x1bada0 | actor_pools_unref | 23 | actor_pool_set_name | src/actor_pool_set_name.c | match | C, MATCH |
| 0x1be540 | model_morph_targets_cb | 8 | model_tables_init | src/model_tables_init.c | match | C, MATCH |
| 0x1bebc8 | model_scale_atomic_cb | 18 | model_group_measure | src/model_group_measure.c | match | C, MATCH |
| 0x1c0ac8 | frameanim_take_first | 3 | model_groups_free_all | src/model_groups_free_all.c | match | C, MATCH |
| 0x1c1dd8 | model_first_atomic_cb | 9 | model_find_skin | src/model_find_skin.c | match | C, MATCH (0000a169) |
| 0x1c1e40 | model_find_geometry_cb | 16 | model_first_atomic | src/model_first_atomic.c | match | C, MATCH |
| 0x1c2858 | actor_fx_pipeline_save_cb | 6 | model_apply_growth | src/model_apply_growth.c | match | C, MATCH |
| 0x1c28a0 | actor_fx_pipeline_restore_cb | 5 | actor_fx_pipeline_save | src/actor_fx_pipeline_save.c | match | C, MATCH |
| 0x1cf7f8 | movie_video_put | 65 | rand_bell | src/rand_bell.c | match | C, MATCH |
| 0x1cfcf0 | matrix_to_4x4 | 39 | frame_world_position | src/frame_world_position.c | match | C, MATCH (with it, matrix_copy_rows, the export function that jumps into it, can be C) |
| 0x1d0028 | vblank_handler | 14 | screen_noop_query | src/screen_noop_query.c | match | C, MATCH |
| 0x1d2388 | anim_compressed_key_blend | 124 | anim_compressed_key_add | src/anim_compressed_key_add.c | match | C, MATCH |
| 0x1d2b38 | anim_compressed_key_stream_size | 4 | anim_compressed_key_mul_recip | src/anim_compressed_key_mul_recip.c | match | C, MATCH |
| 0x1d3168 | model_name_plugin_construct | 6 | anim_compress_keys | src/anim_compress_keys.c | match | C, MATCH |
| 0x1d6e30 | spline_load_two_points | 18 | spline_seek | src/spline_seek.c | match | C, MATCH |
| 0x1d6e78 | spline_load_looped | 141 | spline_seek | src/spline_seek.c | match | C, MATCH (2026-12-25) |
| 0x1d70b0 | spline_load_open | 117 | spline_seek | src/spline_seek.c | match | C, MATCH (2026-12-25) |
| 0x1d9370 | stream_source_callback | 4 | stream_read_range_finish | src/stream_read_range_finish.c | match | C, MATCH |
| 0x1e0b60 | texture_reference_clamp | 7 | texture_dictionary_load | src/texture_dictionary_load.c | match | C, MATCH |
| 0x1e87f0 | light_find_ambient_cb | 6 | light_current_colour | src/light_current_colour.c | match | C, MATCH |
| 0x1e8810 | light_find_any_cb | 4 | light_current_colour | src/light_current_colour.c | match | C, MATCH |
| 0x1e8e50 | clump_find_any_cb | 4 | section_remove_lights | src/section_remove_lights.c | match | C, MATCH |
| 0x1ea0d8 | level_data_read_done | 2 | level_static_init_empty_array32 | src/level_static_init_empty_array32.c | match | C, MATCH (7353f16d) |

## The three written on 2026-12-25

The attempts of 2026-11-18 used Sony's compiler, not the game's. With the right one:

- **spline_load_looped, spline_load_open** (spline_seek.c): vector helpers that work out all three parts before storing them,
  each result in a 16-byte slot, the control points and `w->spline->points[i]` written out at every use, not kept in pointers.
- **pad_state_snapshot_copy** (pad_state_snapshot_save.c): the saved button words are an enumeration, the live ones plain
  ints, so the compiler never takes one for the other.

## The memory-card directory scan at 0x1a1648: left for the big-model run (2026-11-18)

No caller: one word of a table at file offset 0x2fa69c points at it (a CRLHMemCard method, inferred). 372 words, a
2272-byte frame. Arguments: `this` (a0) and the port (a1). What it does (from the words; roles inferred):

- Returns at once unless `card_get_status_flags` has bit 4.
- Builds two 1024-byte path buffers on the stack from strings at 0x3f9600 and 0x410260, then changes the card's
  directory (`sceMcChdir`, `sceMcSync`), retrying up to `this`+0x8f0 times.
- Reads the directory (`sceMcGetDir`, up to 10 entries, into `this`+0x498), retrying the same way.
- For each entry: copies its name into the port's slot table (`this` + 0x8f4 + port * 320 + entry * 40, +0xc),
  builds the entry's sub-path, and reads that sub-directory (`sceMcGetDir`, 8 entries).
  - When there is one, it turns the entry's time (bytes at `this`+0x381..0x386) into BCD, converts it
    through `scf_clock_jst_to_local`, turns it back, and stores the date, the size word (+0x390) and flag 1 in
    the slot.
  - When there is none, it sets flag 3 and copies an 8-byte default name from 0x410278.
- Returns the slot word (`this` + 0x484 + port * 4).

It is hard to byte-match because the BCD conversion is heavily scheduled (`div`, `mult` and `mult1` interleaved,
with many values spilled to the stack), and because the retry loops have spin `nop`s.
