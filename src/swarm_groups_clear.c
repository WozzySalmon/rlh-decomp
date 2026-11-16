/* swarm_groups_clear 0x143ba8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * clears the four swarm groups: owner, count and the sixteen member slots (verified). */
#include "vermin.h"

void swarm_groups_clear(void)
{
    int i;
    int j;

    for (i = 0; i < SWARM_GROUP_COUNT; i++) {
        swarm_groups[i].owner = 0;
        swarm_groups[i].count = 0;
        for (j = 15; j >= 0; j--)
            swarm_groups[i].members[j] = 0;
    }
}
