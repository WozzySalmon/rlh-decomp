/* formation_free_slot 0x125f98: finds the member node (of 64) already holding the creature, else the first free
 * one; -1 when none. */
#include "creature.h"

int formation_free_slot(Creature *creature)
{
    int first_free = -1;
    int i;

    if (formation_nodes[0].creature == creature)
        return 0;
    for (i = 0; ; ) {
        if (formation_nodes[i].creature == 0 && first_free < 0)
            first_free = i;
        i++;
        if (i >= 64)
            break;
        if (formation_nodes[i].creature == creature)
            break;
    }
    /* verified: at i == 64 the original reads the word past the table (formation_nodes[64]) before deciding */
    if (formation_nodes[i].creature != creature)
        return first_free;
    return i;
}
