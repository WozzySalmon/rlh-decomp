/* cheat_reset 0x1ad7c8: byte for byte the original's, its own seven words (match_check.py: MATCH, 2026-11-08).
 * Clears the cheat entry's state: matched index -1, count 0, state 0, armed 0 (verified), then jumps to the routine at 0x1ad7e8 that zeroes the
 * ten recorded presses (inferred: the word before it is alignment padding and it is a memset(cheat, 0, 40) tail; the export merged it into this range). */
#include "cheat.h"

void cheat_reset(CheatInput *cheat)
{
    cheat->matched = -1;
    cheat->count = 0;
    cheat->state = 0;
    cheat->armed = 0;
    cheat_clear_presses(cheat);
}
