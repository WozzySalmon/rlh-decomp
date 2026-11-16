/* effect_name_compare 0x17de20: byte for byte the original's (match_check.py: MATCH, 2026-11-12, one while-shaped
 * loop with break, not a second return, keeps the test at the top; GCC then fills the loop-back branch's delay
 * slot with the increment).
 * Compares two effect names over at most 32 bytes (second minus first, as unsigned bytes); 0 when equal. */
#include "effect.h"

int effect_name_compare(const char *a, const char *b)
{
    int i, diff;

    for (i = 0; i < 32; i++) {
        diff = (unsigned char)b[i] - (unsigned char)a[i];
        if (diff != 0)
            return diff;
        if ((unsigned char)a[i] == 0)
            break;
    }
    return 0;
}
