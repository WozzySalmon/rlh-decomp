/* screen33_input 0x169820: the main menu's input: any input restarts the
 * idle clock; Up / Down move the row (sound 0x158, wait for it); Cross
 * opens New Game (row 0), Load (row 1: the card check) or Options (row 2);
 * 30 s idle plays the attract movie (unless in state 5) (verified). */
#include "screen.h"
#include "gameplay.h"
#include "sound.h"

void screen33_input(void)
{
    Actor *player;

    if (menu_idle_start == 0)
        menu_idle_start = update_counter;
    if ((pad_pressed & 0xf8f0) || pad_sticks[0] != 0.0f || pad_sticks[1] != 0.0f
        || pad_sticks[2] != 0.0f)
        menu_idle_start = update_counter;
    player = controlled_actor;
    player->flags |= 0x200000;   /* (open) */

    if (pad_pressed & 0x4000) {
        menu_row = (menu_row + 1) % 3;
        ui_sound_play(0x158);
    }
    if (pad_pressed & 0x1000) {
        menu_row = menu_row - 1;
        if (menu_row < 0)
            menu_row = 2;
        ui_sound_play(0x158);
    }
    if (pad_pressed & 0x40) {
        int waited = 0;
        int handle;

        switch (menu_row) {
        case 1:
            menu_block.bytes[4] = 0;
            menu_block.bytes[6] = 0;
            screen_push(0x20);
            screen_push(0x27);
            screen_push(0x3e);
            screen_push_enter(0x22, 1);
            break;
        case 2:
            screen_push(0x20);
            screen_push(2);
            screen_push_enter(0x22, 1);
            break;
        case 0:
            screen_push_enter(0x41, 1);
            break;
        default:
            break;
        }
        handle = ui_sound_play(0x158);
        sound_frame_update();
        while (sound_handle_status(handle) != 0 && waited < 300) {
            sound_sync();
            waited++;
        }
    }
    if ((float)(update_counter - menu_idle_start) * (1.0f / 30.0f) > 30.0f) {
        if (game_state != 5)
            movie_play(attract_movie, 1);
        menu_idle_start = update_counter;
    }
    if (update_counter < menu_idle_start)
        menu_idle_start = update_counter;
    screen63_input();
}
