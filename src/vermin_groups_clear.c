/* vermin_groups_clear 0x1433a0: byte for byte the original's (match_check.py: MATCH, 2026-11-09, since
 * VerminGroup's slots are an array: pass 2, batch 034).
 * Frees all four vermin groups (no owner, no count, both slots empty, the second first) and forgets the shared vermin
 * texture (verified from the words). */
#include "vermin.h"

void vermin_groups_clear(void)
{
    int i;
    int j;

    for (i = 0; i < VERMIN_GROUP_COUNT; i++) {
        vermin_groups[i].owner = 0;
        vermin_groups[i].count = 0;
        for (j = 1; j >= 0; j--)
            vermin_groups[i].slots[j].actor = 0;
    }
    vermin_texture_shared = 0;
}
