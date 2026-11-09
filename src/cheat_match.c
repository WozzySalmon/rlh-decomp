/* cheat_match 0x1ad2b8: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Looks the ten recorded presses up among the registered cheats: an entry whose ten button words (its first 40 bytes) all equal the presses
 * is the match; its index goes to cheat->matched and the result is 1, else 0 (verified from the words; the entry's field names inferred).
 * The registered count (+0x64) and the entry list's real length (10) are beyond cheat.h's struct (verified: cheat_register), so they are read by offset. */
#include "cheat.h"

int cheat_match(CheatInput *cheat)
{
    int i;
    int k;
    int same;
    unsigned int *code;

    for (i = 0; i < CHEAT_ENTRY_COUNT(cheat); i++) {
        code = (unsigned int *)cheat->entries[i];
        same = 0;
        for (k = 0; k < 10; k++) {
            if (code[k] == cheat->presses[k])
                same++;
        }
        if (same == 10) {
            cheat->matched = i;
            return 1;
        }
    }
    return 0;
}
