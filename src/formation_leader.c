/* formation_leader 0x126490: The first member of the formation at the creature's index (+0x230); 0 when the index is
 * 32 or more (verified). */
#include "creature.h"

Creature *formation_leader(Creature *creature)
{
    unsigned int index = creature->formation_index;

    if (index >= 32)
        return 0;
    return formation_rows[index].members->creature;
}
