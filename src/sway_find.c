/* sway_find 0x19f508: the sway record of an actor in the ten-slot table, or 0. */
#include "sway.h"

SwayRecord *sway_find(Actor *actor)
{
    int i;

    if (!actor)
        return 0;
    for (i = 0; i < 10; i++)
        if (sway_table[i].used && sway_table[i].actor == actor)
            return &sway_table[i];
    return 0;
}
