/* vermin_groups_clear 0x1433a0: UNCHECKED (match_check.py: NO MATCH, 19 words differ, ours 31 words, original 31; the same instructions, but the original's inner slot address is (28i + 8) + (base + 12) in one register and the group index sits in a0, where ours adds the 8 inside the loop and keeps the index in v1). v */
#include "vermin.h"

void vermin_groups_clear(void)
{
    int i;
    int j;

    for (i = 0; i < VERMIN_GROUP_COUNT; i++) {
        vermin_groups[i].owner = 0;
        vermin_groups[i].count = 0;
        for (j = 1; j >= 0; j--)
            (&vermin_groups[i].slot0)[j * 2] = 0;
    }
    vermin_texture_shared = 0;
}
