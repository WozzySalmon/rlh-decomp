/* screen13_exit 0x169030: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * The CCT menu closes: resumes play, clears the terminal's use flag and fades the tint out over 10 frames. */
#include "cct.h"
#include "screen.h"
#include "trigger.h"

void screen13_exit(void)
{
    game_sub_mode = 0;
    trigger_set(cct_screen.flag_use, 0);
    cct_screen.active = 0;
    game_over_set_state(black_tint[0], black_tint[1], black_tint[2], 10, black_tint[3], 1, 0);
}
