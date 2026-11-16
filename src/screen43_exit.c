/* screen43_exit 0x17adb0: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Starts the black screen tint out over 10 updates (verified). */
#include "screen.h"

void screen43_exit(void)
{
    game_over_set_state(black_tint[0], black_tint[1], black_tint[2], 10, black_tint[3], 1, 0);
}
