/* trigger_clear_all 0x192f90: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * Clears all 256 trigger flags, then sets flag 0 (always set) and clears flag 255 (always clear) (verified from
 * the disassembly). The original takes the walk's start from the count: `trigger_flags + i` with i = 255 is
 * built as the array's address plus a second addiu, and the same base register serves the two flag stores. */
#include "trigger.h"

void trigger_clear_all(void)
{
    int i;
    unsigned char *flag;

    i = 255;
    flag = trigger_flags + i;
    do {
        *flag-- = 0;
    } while (--i >= 0);
    trigger_flags[TRIGGER_ALWAYS] = 1;
    trigger_flags[TRIGGER_NEVER] = 0;
}
