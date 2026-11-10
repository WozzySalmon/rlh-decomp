/* keypad_open 0x16a390: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Opens the keypad: sets it up, clears the
 * pad's pressed bits, pauses the game (sub-mode 2), plays 0x15b and pushes
 * screens 0x2b and 0x2c (verified). */
#include "screen.h"

void keypad_open(struct Actor *target, int code)
{
    pad_pressed = 0;
    keypad_setup(target, code);
    game_sub_mode = 2;
    ui_sound_play(0x15b);
    screen_push(0x2b);
    screen_push_enter(0x2c, 1);
}
