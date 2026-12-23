/* screen33_input 0x169820: the main menu's input: any input restarts the
 * idle clock; Up / Down move the row (sound 0x158, wait for it); Cross
 * opens New Game (row 0), Load (row 1: the card check) or Options (row 2);
 * 30 s idle plays the attract movie (unless in state 5) (verified). */
#include "screen.h"
#include "gameplay.h"
#include "sound.h"

/* The original reads and writes the idle clock gp-relative (lw/sw -29524(gp)),
 * so it is this file's own copy of the header's declaration (verified: the
 * words at +0x4 and +0x24 are gp-relative in the original). */
OWN(0x40fc1c, unsigned int menu_idle_start);

void screen33_input(void)
{
    Actor *player;

    if (menu_idle_start == 0)
        menu_idle_start = update_counter;
    if ((pad_ports[0].word_108 & 0xf8f0)
        || *(float *)&pad_ports[0].extra[0] != 0.0f
        || *(float *)&pad_ports[0].extra[1] != 0.0f
        || *(float *)&pad_ports[0].extra[2] != 0.0f)
        menu_idle_start = update_counter;
    player = controlled_actor;
    player->flags |= 0x200000;   /* (open) */

    if (pad_ports[0].word_108 & 0x4000) {
        /* An empty asm keeps the store out of ui_sound_play's delay slot and
         * leaves a0 free for the call's argument, as in the original (open:
         * 12 words still differ here, the row /3's registers among them). */
        menu_row = (menu_row + 1) % 3;
        asm volatile("" ::: "memory");
        ui_sound_play(0x158);
    }
    if (pad_ports[0].word_108 & 0x1000) {
        int row;

        /* The original's read and store of the row are volatile: the load stays
         * out of the branch delay slot and the bound test reads its own copy
         * (verified: +0x1b8, +0x1c8, +0x1d0 in the original). */
        row = (unsigned char)*(volatile unsigned char *)&menu_row - 1;
        *(volatile signed char *)&menu_row = row;
        if ((signed char)row < 0)
            menu_row = 2;
        ui_sound_play(0x158);
    }
    if (pad_ports[0].word_108 & 0x40) {
        int waited;
        int handle;

        /* An empty asm starts the switch in a block of its own, so the pad
         * test's delay slot takes the row's case constant, not its load (as
         * in the original). */
        asm volatile("" ::: "memory");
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
