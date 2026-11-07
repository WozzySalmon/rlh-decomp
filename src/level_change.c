/* level_change 0x1adc70: one update of the level (the checker's entry). Sets
 * the fog constants, carries out a pending level change, then, while the game
 * is running and the screen has faded in, steps the state and the world;
 * death_push, the stream finish and the frame counter run every call.
 * Every global is read and written at the point of use (LOAD_WORD, level.h)
 * so that no address stays in a saved register: the frame is the original's
 * 0x10 bytes. */
#include "level.h"
#include "system.h"
#include "bitmap.h"
#include "matanim.h"
#include "shield.h"
#include "stream.h"

void level_change(void)
{
    float near = GAME_VIEW_FIELD(float, 0x80);
    float far = GAME_VIEW_FIELD(float, 0x84);
    float k;

    k = (view_depth_max - view_depth_min) / (1.0f / near - 1.0f / far);
    GAME_VIEW_FIELD(float, 0x8c) = k;
    GAME_VIEW_FIELD(float, 0x90) = view_depth_max - near * k;

    while (LOAD_WORD(level_requested) != LOAD_WORD(game_state) || LOAD_WORD(level_request_pending)) {
        if (!state_can_load(LOAD_WORD(level_requested))) {
            STORE_WORD(level_request_pending, 0);
            STORE_WORD(level_requested, LOAD_WORD(game_state));
        } else {
            char *name;

            __asm__ __volatile__("lw $8, level_requested\n\t"      /* the row's name: table + 0x28 x number + 4 */
                                 "sll $9, $8, 3\n\t"
                                 "sll $8, $8, 5\n\t"
                                 "addu $8, $8, $9\n\t"
                                 "lw %0, game_state_table+4($8)"
                                 : "=r"(name) : : "$8", "$9", "memory");
            debug_printf(ADDRESS_OF(level_change_format), name);
            STORE_WORD(level_request_pending, 0);
            state_leave();
            level_load();
        }
        if (LOAD_WORD(level_opening_movie)) {
            STORE_WORD(level_opening_movie, 0);
            movie_play(ADDRESS_OF(level_opening_movie_name), 1);
        }
    }

    bitmap_slot_free(5, 7);
    pad_state_snapshot_save();
    sound_frame_update();
    if ((unsigned int)(LOAD_WORD(game_sub_mode) + 1) < 2 && fade_done()) {
        int leaving;

        state_tick();
        if (LOAD_WORD(game_sub_mode) == 3 || LOAD_WORD(game_sub_mode) == 4)
            leaving = 0;
        else
            leaving = LOAD_WORD(level_requested) == LOAD_WORD(game_state) && !LOAD_WORD(level_request_pending);
        if (leaving)
            script_level_leave_effects();
        bolts_update(1.0f / 30.0f);
        music_cues_update();
        actors_update_all();
        triggers_update_all();
        collision_update();
        ring_fx_update_jump();
        actors_update_kind(0xb);
        actors_delete_level();
        actors_free_deleted();
        shield_flash_timers_update();
        wave_update();
        matanim_flip_update();
        matanim_update();
    }
    death_push();
    stream_read_range_finish();
    STORE_WORD(level_update_counter, LOAD_WORD(level_update_counter) + 1);
}
