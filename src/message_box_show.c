/* message_box_show 0x16a2d8: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Opens the message box: sets it up, clears the
 * pad's pressed bits, pauses the game (sub-mode 2), plays 0x15b and pushes
 * screens 0x24 and 0x25 (verified). */
#include "screen.h"

void message_box_show(char *text, int a1, int a2, int a3, int a4)
{
    pad_pressed = 0;
    message_box_set((int)text, a1, a2, a3, a4);
    game_sub_mode = 2;
    ui_sound_play(0x15b);
    screen_push(0x24);
    screen_push_enter(0x25, 1);
}
