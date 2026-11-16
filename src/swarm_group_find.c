/* swarm_group_find 0x143c28: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * the index (0 to 3) of the swarm group a hive owns, 4 when it owns none (verified). */
#include "vermin.h"

int swarm_group_find(Actor *hive)
{
    int i = 0;

    while (i < SWARM_GROUP_COUNT && swarm_groups[i].owner != hive)
        i++;
    return i;
}
