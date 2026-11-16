/* formation_index_of 0x125f58: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * The index of the formation whose first member is the creature, -1 for none (verified). */
#include "creature.h"

int formation_index_of(Creature *creature)
{
    int i;

    for (i = 0; i < 32; i++)
        if (formation_rows[i].members->creature == creature)
            return i;
    return -1;
}
