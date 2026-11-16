/* cct_open 0x16a318: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Opens the CCT menu (screen 13): sets it up, pauses the game and plays sound 0x15b. */
#include "cct.h"
#include "screen.h"

void cct_open(Actor *cct)
{
    pad_pressed = 0;
    cct_setup(cct);
    game_sub_mode = 2;
    ui_sound_play(0x15b);
    screen_push_enter(13, 1);
}
