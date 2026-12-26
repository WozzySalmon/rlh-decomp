/* vermin_reset_all 0x1425d0: level-load reset: clears the vermin groups, then the swarm groups (verified). */
#include "vermin.h"
#include "level.h"

void vermin_reset_all(void)
{
    vermin_groups_clear();
    swarm_groups_clear();
}
