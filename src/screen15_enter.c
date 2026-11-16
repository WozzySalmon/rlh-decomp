/* screen15_enter 0x1791b8: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Starts the black screen tint over 10 updates and menu model 0x142's clip, slow (verified). */
#include "screen.h"

void screen15_enter(void)
{
    game_over_set_state(black_tint[0], black_tint[1], black_tint[2], 10, black_tint[3], 0, 1);
    menu_models_start_clips(0x142, 0x142, 1);
}
