/* message_box_show 0x16a2d8: opens the message box: sets it up, clears the
 * pad's pressed bits, pauses the game (sub-mode 2), plays 0x15b and pushes
 * screens 0x24 and 0x25 (verified). */
#include "screen.h"

void message_box_show(void)
{
    pad_pressed = 0;
    message_box_set();
    game_sub_mode = 2;
    ui_sound_play(0x15b);
    screen_push(0x24);
    screen_push_enter(0x25, 1);
}
