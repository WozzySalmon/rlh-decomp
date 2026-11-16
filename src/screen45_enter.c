/* screen45_enter 0x17ae28: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Starts the screen tint (black_tint over 10 updates, hold 1; verified from the words). */
#include "screen.h"

void screen45_enter(void)
{
    game_over_set_state(black_tint[0], black_tint[1], black_tint[2], 10, black_tint[3], 1, 0);
}
