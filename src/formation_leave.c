/* formation_leave 0x126760: takes the creature out of its formation's member list, frees its node and sets its formation index to -1. */
#include "creature.h"

void formation_leave(Creature *creature)
{
    unsigned int index = creature->formation_index;
    FormationNode *node;

    if (index >= 32)
        return;
    for (node = formation_rows[index].members; node; node = node->next) {
        if (node->creature == creature)
            break;
    }
    if (!node)
        return;
    if (node->prev)
        node->prev->next = node->next;
    if (node->next)
        node->next->prev = node->prev;
    if (formation_rows[index].members == node)
        formation_rows[index].members = node->next;
    node->prev = 0;
    creature->formation_index = -1;
    node->creature = 0;
    node->next = 0;
}
