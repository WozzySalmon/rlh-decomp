/* vermin_group_find 0x1425f0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, a for loop whose
 * body only breaks on the owner, with one return of i after it, so the bound test is the loop top and the
 * increment sits in the back branch's delay slot).
 * The index (0 to 3) of the swarm group a creature owns, 4 when it owns none (verified). */
#include "vermin.h"

int vermin_group_find(Actor *creature)
{
    int i;

    for (i = 0; i < VERMIN_GROUP_COUNT; i++) {
        if (vermin_groups[i].owner == creature)
            break;
    }
    return i;
}
