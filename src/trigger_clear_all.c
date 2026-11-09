/* trigger_clear_all 0x192f90: UNCHECKED (match_check.py: NO MATCH, 3 words differ, ours 16 words, original 16; the original builds the base address once
 * (`addiu v0,a0,6240` then `+255`) where ours folds the 255 into a second lui).
 * Clears all 256 trigger flags, then sets flag 0 (always set) and clears flag 255 (always clear) (verified from
 * the disassembly). */
#include "trigger.h"

void trigger_clear_all(void)
{
    int i;
    unsigned char *flag;

    i = 255;
    flag = &trigger_flags[255];
    do {
        *flag-- = 0;
    } while (--i >= 0);
    trigger_flags[TRIGGER_ALWAYS] = 1;
    trigger_flags[TRIGGER_NEVER] = 0;
}
