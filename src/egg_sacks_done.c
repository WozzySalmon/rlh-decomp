/* egg_sacks_done 0x12f1d0: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * 1 when no hatchling lives and no slot of the sack table has its flag set (inferred: the flag marks a sack in
 * flight), else 0. */
#include "egg.h"

int egg_sacks_done(void)
{
    int i;

    if (egg_hatchling_count > 0)
        return 0;
    for (i = 0; i < 32; i++)
        if (egg_sack_table[i].dropped != 0)
            break;
    return i == 32;
}
