/* level_change 0x1adc70: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since it is plain C:
 * the level-change block repeats under one while test, view_depth_max is read once into a local, and the leave
 * test keeps sub_mode 3 and 4 as two separate compares (a `== 3 || == 4` pair folds into a range check) with one
 * zero arm shared by the later conditions, so leaving stays 0 or 1 and is not a setcc; view_depth_max and
 * view_depth_min are the file's own OWN data).
 * One update of the level (the checker's entry). Sets
 * the fog constants, carries out a pending level change, then, while the game
 * is running and the screen has faded in, steps the state and the world;
 * death_push, the stream finish and the frame counter run every call.
 * Plain C: the frame is the original's 0x10 bytes. */
#include "level.h"
#include "actor_kind.h"
#include "system.h"
#include "bitmap.h"
#include "matanim.h"
#include "shield.h"
#include "stream.h"

OWN(0x410310, float view_depth_max);
OWN(0x410314, float view_depth_min);

void level_change(void)
{
    float near = GAME_VIEW_FIELD(float, 0x80);
    float far = GAME_VIEW_FIELD(float, 0x84);
    float depth_max = view_depth_max;
    float k;

    k = (depth_max - view_depth_min) / (1.0f / near - 1.0f / far);
    GAME_VIEW_FIELD(float, 0x8c) = k;
    GAME_VIEW_FIELD(float, 0x90) = depth_max - near * k;

    while (level_requested != game_state || level_request_pending) {
        if (state_can_load(level_requested)) {
            debug_printf(level_change_format, game_state_table[level_requested].name);
            level_request_pending = 0;
            state_leave();
            level_load();
        } else {
            level_request_pending = 0;
            level_requested = game_state;
        }
        if (level_opening_movie) {
            level_opening_movie = 0;
            movie_play(level_opening_movie_name, 1);
        }
    }

    bitmap_slot_free(5, 7);
    pad_state_snapshot_save();
    sound_frame_update();
    if ((unsigned int)(game_sub_mode + 1) < 2 && fade_done()) {
        int leaving;

        state_tick();
        if (game_sub_mode == 3)
            leaving = 0;
        else if (game_sub_mode == 4)
            leaving = 0;
        else if (level_requested != game_state || level_request_pending)
            leaving = 0;
        else
            leaving = 1;
        if (leaving)
            script_level_leave_effects();
        bolts_update(1.0f / 30.0f);
        music_cues_update();
        actors_update_all();
        triggers_update_all();
        collision_update();
        ring_fx_update_jump();
        actors_update_kind(KIND_CAMERA);
        actors_delete_level();
        actors_free_deleted();
        shield_flash_timers_update();
        wave_update();
        matanim_flip_update();
        matanim_update();
    }
    death_push();
    stream_read_range_finish();
    level_update_counter = level_update_counter + 1;
}
