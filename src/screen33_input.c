/* screen33_input 0x169820: UNCHECKED (match_check.py: NO MATCH, 122 words differ, ours 169 words, original 176;
 * without the pins the divisor 3 and the row take other registers, and the row byte's load and store move into the
 * branches' delay slots (the volatile casts that held them went); 2026-11-20: was a forced match, its two register
 * pins, two empty asms and two volatile casts dropped by the owner's rule of 2026-11-19).
 * The forced match's notes: the row and
 * divisor pins put the divisor in the Up test slot, a live case-1 constant fills the Cross test's slot, and one
 * memory barrier keeps the row store out of the sound call's delay slot.
 * The main menu's input: any input restarts the
 * idle clock; Up / Down move the row (sound 0x158, wait for it); Cross
 * opens New Game (row 0), Load (row 1: the card check) or Options (row 2);
 * 30 s idle plays the attract movie (unless in state 5) (verified). */
#include "screen.h"
#include "gameplay.h"
#include "sound.h"

OWN(0x40fc1c, unsigned int menu_idle_start);   /* screen.h names it; gp-relative here, so this file's own */

void screen33_input(void)
{
    Actor *player;

    if (menu_idle_start == 0)
        menu_idle_start = update_counter;
    if ((pad_ports[0].pressed & 0xf8f0)
        || *(float *)&pad_ports[0].extra[0] != 0.0f
        || *(float *)&pad_ports[0].extra[1] != 0.0f
        || *(float *)&pad_ports[0].extra[2] != 0.0f)
        menu_idle_start = update_counter;
    player = controlled_actor;
    player->flags |= 0x200000;   /* (open) */

    if (pad_ports[0].pressed & 0x4000) {
        int three = 3;
        int row;
        row = menu_row;
        menu_row = (row + 1) % three;
        ui_sound_play(0x158);
    }
    if (pad_ports[0].pressed & 0x1000) {
        int row;

        /* The byte is read unsigned and its copy tested signed. */
        row = (unsigned char)*(unsigned char *)&menu_row - 1;
        *(signed char *)&menu_row = row;
        if ((signed char)row < 0)
            menu_row = 2;
        ui_sound_play(0x158);
    }
    if (pad_ports[0].pressed & 0x40) {
        int waited;
        int handle;

        int one = 1;

        switch (menu_row) {
        case 1:
            menu_block.bytes[4] = 0;
            menu_block.bytes[6] = 0;
            screen_push(0x20);
            screen_push(0x27);
            screen_push(0x3e);
            screen_push_enter(0x22, 1);
            break;
        case 0:
            screen_push_enter(0x41, 1);
            break;
        case 2:
            screen_push(0x20);
            screen_push(2);
            screen_push_enter(0x22, 1);
            break;
        default:
            break;
        }
        handle = ui_sound_play(0x158);
        waited = 0;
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
