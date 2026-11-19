/* cheat_reset 0x1ad7c8: byte for byte the original's, its own seven words (match_check.py: MATCH, 2026-11-08).
 * Clears the cheat entry's state: matched index -1, count 0, state 0, armed 0 (verified), then jumps to
 * cheat_clear_presses (0x1ad7e8), written below, which zeroes the ten recorded presses. */
#include "cheat.h"
#include "save.h"

void cheat_reset(CheatInput *cheat)
{
    cheat->matched = -1;
    cheat->count = 0;
    cheat->state = 0;
    cheat->armed = 0;
    cheat_clear_presses(cheat);
}

/* cheat_clear_presses 0x1ad7e8 (no export entry: the export folds it into cheat_reset's range, so it is written
 * here, right after it, and compared as part of it). Zeroes the ten recorded presses, the record's first 40 bytes:
 * a jump to memset (verified from the words). */
void cheat_clear_presses(CheatInput *cheat)
{
    memset(cheat, 0, 40);
}
