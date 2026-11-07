/* vermin_group_find 0x1425f0: the index (0 to 3) of the swarm group a creature owns, 4 when it owns none (verified). */
#include "vermin.h"

int vermin_group_find(Actor *creature)
{
    int i;

    for (i = 0; i < VERMIN_GROUP_COUNT; i++) {
        if (vermin_groups[i].owner == creature)
            return i;
    }
    return VERMIN_GROUP_COUNT;
}
