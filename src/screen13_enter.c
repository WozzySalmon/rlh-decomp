/* screen13_enter 0x168ff0: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * The CCT menu comes up: marks it active and fades to the black tint over 10 frames. */
#include "cct.h"
#include "screen.h"

void screen13_enter(void)
{
    cct_screen.active = 1;
    game_over_set_state(black_tint[0], black_tint[1], black_tint[2], 10, black_tint[3], 0, 1);
}
