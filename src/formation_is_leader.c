/* formation_is_leader 0x126450: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * True when the creature is the first member of the formation at its index (+0x230); false for an index of 32 or
 * more (verified). */
#include "creature.h"

int formation_is_leader(Creature *creature)
{
    unsigned int index = creature->formation_index;

    if (index >= 32)
        return 0;
    return formation_rows[index].members->creature == creature;
}
