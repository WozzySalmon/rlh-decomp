/* receipt_show 0x16a350: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Opens the pickup receipt: sets it up, clears the
 * pad's pressed bits, pauses the game (sub-mode 2), plays 0x15b and pushes
 * screens 0xe and 0xf (verified). */
#include "screen.h"

void receipt_show(struct ContainerItem *items, int count)
{
    pad_pressed = 0;
    receipt_set(items, count);
    game_sub_mode = 2;
    ui_sound_play(0x15b);
    screen_push(0xe);
    screen_push_enter(0xf, 1);
}
