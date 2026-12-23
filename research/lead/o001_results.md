# Batch o001: the offsets job

37 files. In each one the reads and writes by raw byte offset were replaced with the named field of
the struct the pointer really points at, where a header already names that field at that offset.
No header was changed. Every file's code is unchanged: `scripts/linkhash.py` over the batch before and
after the edits gives the same hash on all 37 lines (no `BROKEN`), and `scripts/match_check.py` gives
the same verdict and the same differ count on every file as before the edits (24 of 37 MATCH before,
24 after; the other 13 were UNCHECKED/NO MATCH before and are unchanged in word count).

Checks run (final state):

- `python3 scripts/linkhash.py` on the batch: 0 broken of 37, every hash equal to the before snapshot.
- `python3 scripts/match_check.py` on the batch: same lines as `baseline.txt` (verdicts and counts).
- `python3 scripts/wrap_first_line.py --check` on the batch: 0 file(s) to wrap.

## Offsets replaced

| file | pointer + offset | field now used |
|---|---|---|
| ammo_detonate.c:126, 155 | path_point_position(a->attach) + 0x20 | `RwMatrix.at` (the attach matrix's third row) |
| ammo_update.c:129, 159 | path_point_position(a->attach) + 0x20 | `RwMatrix.at` |
| ammo_update.c:178 | (Attach *)a->attach + 0x10 | `Attach.parent` |
| biogrowth_update.c:54 | actor + 0x54 | `Actor.fx_mode` |
| camera_create_view.c:16, 35 | game_view + 0x64 | `RwCamera.unknown_64` (the field set to the depth raster; kept as an int store) |
| camera_follow_distance.c:38 | hit + 0x20 (hit is `Actor *actor_segment_query`) | `Actor.kind` |
| camera_look_point.c:28 | target + 0x104 | `Actor.class_flags` |
| camera_look_point.c:37 | target + 0x124 | `Actor.field_124` (the eye height) |
| collision_surface_hit_cb.c:18 | sector + 0x04 | `WorldSector.surfaces` |
| collision_surface_hit_cb.c:19 | sector + 0x8c | `WorldSector.surface_base` |
| debug_draw_box.c:60, 61, 71, 72 | vertex + 0x1c, + 0x20 | `Im3DVertex.u`, `.v` |
| debug_line_vertex_set.c:23, 24 | vertex + 0x1c, + 0x20 | `Im3DVertex.u`, `.v` |
| door_blocked_check.c:24 | atomic + 0x18 | `RpAtomic.geometry` |
| door_release.c:8 | body + 0x0c | `Body.pre_cb` |
| effect_create.c:47, 48, 49 | instance + 0x54, + 0x50, + 0x58 | `EffectInstance.emitters`, `.scale`, `.particles` (the stores stay untyped: `*(int *)&...`) |
| effect_create.c:97, 98 | effect_system.active + 0x60; instance + 0x5c | `EffectInstance.prev`, `.next` (same untyped stores) |
| egg_spawner_init.c:25 | spawner->anim + 0x4c | `AnimState.root_scale` (cleared as a word, as the original does) |
| fx_light_pipeline_create_instance.c:14 | pipeline + 0x2c | `RxPipelineHeader.flags_a` |
| fx_static_register_instance.c:36 | d + 0x10 | `FxStaticInstance.phase_start` |
| fx_static_register_instance.c:38 | d + 0x30 | `FxStaticInstance.gloss_offset_start_x` |
| fx_static_register_instance.c:39 | d + 0x4c | `FxStaticInstance.highlight_offset_start_x` |
| hit_surface_word.c:10 | object + name_plugin_offset + 0x04 | `ModelNameData.surface` (model_name.h now included) |
| holo_target_lower.c:11 | ACTOR_BODY(actor) + 0x154 | `Body.wall_kind` |
| holo_target_update.c:30, 37 | ACTOR_BODY(actor) + 0x154 | `Body.wall_kind` |
| invisible_door_delete.c:9 | actor->body + 0x0c | `Body.pre_cb` |
| invisible_door_update.c:32, 52 | actor + 0x104 | `Actor.class_flags` |
| iris_door_serialize.c:16 | actor + 0x17c | `DoorData.flag_a` |
| iris_door_serialize.c:17 | data + 0x28 | `DoorData.requested` |
| letterbox_draw.c:24 | game_view + 0x80 | `RwCamera.near_plane` |
| level_persist_restore.c:76 | controlled_actor + 0x26c | `ACTOR_HEALTH` (actor.h's accessor for `short` at +0x26c) |
| level_persist_store.c:59 | controlled_actor + 0x26c | `ACTOR_HEALTH` |
| lightning_init.c:12 | d + 0x70 | `LightningData.unknown_70` (the field is still unnamed; kept a float load) |

## Offsets left

| file:line | pointer + offset | what I think it is |
|---|---|---|
| automap_build_grid.c:46 | geometry + 0x10 | the geometry's triangle count (model.h's note names it; `RpGeometry` keeps 0x0e..0x17 in `unknown_0e` and `AutomapGeometry` in `unknown_00`) |
| automap_restore_section_new.c:15 | floors[floor].geometry + 0x14 | the geometry's vertex count (same gap in `RpGeometry` / `AutomapGeometry`) |
| automap_restore_section_saved.c:18 | floors[floor].geometry + 0x14 | the geometry's vertex count (same gap) |
| bsp_build_from_geometry.c:55 | rw_world_find_owner_of_sector(geometry) + 0x08 | the world's flags word; bit 0: strips, else a list. No header struct for a RenderWare world (world.h has only the game's section record) |
| camera_reset.c:21, 22, 23 | camera + 0x20, + 0x24, + 0x28 | three words inside `Camera.unknown_1c` (0x1c..0x2b); roles unknown |
| card_save_dir_used_clusters.c:54 | card + (i << 6) + 0x290 | `card->contents[i].size` (`McTable.size`, +0x10 of the entry). The field form hoists `card + 0x290` out of the loop and the hash changes, so the address sum stays |
| card_delete_save_dir.c:77 | card + (i << 6) + 0x290 | `card->contents[i].size`; same reason |
| card_delete_save_dir.c:84 | card + (i << 6) + 0x2a0 | `card->contents[i].name` (`McTable.name`, +0x20 of the entry); same reason |
| collision_surface_hit_cb.c:19 | triangle + 0x18 | the triangle's surface index word (the sector's `surfaces` entry it picks; `WorldTriangle` keeps 0x0c..0x1b open) |
| collision_surface_hit_cb.c:20 | rw_world_find_owner_of_sector(sector) + 0x10 | the world's surface/material array; the surface id indexes it, one int an entry |
| fx_mat_bridge.c:116 | instance + 0x3c | the instance's colour pointer (three floats scaled to 0..255); the effects node's instance record has no struct in a header (`ModelInstance` ends at 0x30) |
| fx_mat_bridge.c:133 | instance + 0x40 | picks one of three packet tails |
| fx_mat_bridge.c:154 | instance + 0x2b | a byte holding packed draw bits (`ModelInstance.unknown_2b[0]`) |
| fx_mat_bridge.c:155 | instance + 0x04 | pointer to a shared record (`ModelInstance.unknown_00[4]`) |
| fx_mat_bridge.c:156, 163 | shared + 0x24, shared + 0x20 | the shared record's word pointers: 0x24 the texture-data reference, 0x20 a word ORed into the packet |
| fx_mat_bridge.c:161 | instance + 0x30 | pointer to a buffer-owner pointer (the record the file's own `FxBufferOwner` describes) |
| fx_pipeline_node_render.c:76 | instance + 0x2c | the atomic's mesh data (compared with `mesh + record_offset + 16` to tell a skinned atomic) |
| fx_pipeline_node_render.c:142 | instance + 0x3c | the instance's colour pointer (three floats) |
| fx_pipeline_node_render.c:160 | instance + 0x40 | picks one of three packet tails |
| fx_pipeline_node_render.c:181 | instance + 0x2b | the byte holding packed draw bits |
| fx_pipeline_node_render.c:182 | instance + 0x04 | pointer to the shared record |
| fx_pipeline_node_render.c:183, 190 | shared + 0x24, shared + 0x20 | as in fx_mat_bridge |
| fx_pipeline_node_render.c:188 | instance + 0x30 | pointer to a buffer-owner pointer |
| iris_door_serialize.c:19, iris_door_update.c:22 | datablock + 0x78 | the iris door's deform index (word 30). iris_door.h's `IRIS_DOOR_INDEX` names the word through actor +0x1e0; reading it through the actor changes the built address, so it stays on the block base. Header conflict for the lead: `DoorData.spawn_pos` (RwV3d at +0x70) puts its z at +0x78, the same word |
| level_persist_restore.c:72, 74 | data block + 0xbc, + 0xc0 | `Player.saved_224` (armour charges), `Player.saved_228`. The field form adds 0x224 to the actor instead of 0xbc to the block and the hash changes |
| level_persist_store.c:60, 61 | data block + 0xbc, + 0xc0 | the same two words; same reason |
| level_persist_store.c:40 | slot data + 0x6000 | `PersistSlot.size` (`slot->size` at +0x6004). The field form changes the offset and register used and the hash changes |
| matanim_get_slot_index.c:11, matanim_set_slot_index.c:11 | material + matanim_plugin_offset | the material plugin's first word, the slot index. No header struct for the plugin data; the offset global is named |
| biogrowth_update.c:30-52 | actor data block + 0x24 .. + 0x7c | the growth parameter words (word N at +4N; the 23 words are copied into the local `GrowthParameters` in this order). No struct in a header; `FxStaticInstance` is the effect's record, not this one |
| ammo_detonate.c:25-29, 31 and the uses of FL/IN/BY/VEC/SLOT | this function's own stack block | the 16-byte frame slots the original addresses (kept so the frame and `explosion_spawn`'s copy match); not a struct any header names |
