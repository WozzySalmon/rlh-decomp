/* continue_screen 0x169428: the continue screen's input (after death): Up
 * or Down toggles Yes / No; Cross plays sound 0x15a, waits for it (at most
 * 300 sound updates), resumes play and requests the level again (Yes: load
 * mode 4 with a checkpoint, else 1) or state 0 with load mode 1 (No) (verified). */
#include "screen.h"
#include "gameplay.h"
#include "save.h"
#include "sound.h"

void continue_screen(void)
{
    if (pad_pressed & 0x5000) {
        ui_sound_play(0x158);
        continue_cursor ^= 1;
    }
    if (pad_pressed & 0x40) {
        int waited = 0;
        int handle;

        sound_stop_all(1);
        handle = ui_sound_play(0x15a);
        sound_frame_update();
        while (sound_handle_status(handle) != 0 && waited < 300) {
            sound_sync();
            waited++;
        }
        game_sub_mode = 0;
        ACTOR_STATE(controlled_actor) = 1;
        game_over_set(0, 0, -1);
        screen_pop();
        if (continue_cursor) {
            level_request(0);
            save_set_load_mode(1);
        } else {
            level_request(game_state);
            save_set_load_mode(checkpoint_present ? 4 : 1);
        }
        game_sub_mode = 0;
        screen_pop_to_game();
        game_over_set_state(black_tint[0], black_tint[1], black_tint[2], 0, black_tint[3], 1, 0);
        continue_open = 0;
    }
    screen63_input();
}
