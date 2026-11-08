/* creature_join_formation 0x126280: puts the creature in its formation's member list (a free node of the 64): out of any list it was in, in rank order after the run of consecutive ranks from the head; 0 when no node is free or its formation index is out of range. */
#include "creature_update.h"
#include "creature.h"

int creature_join_formation(Creature *creature)
{
    int slot = formation_free_slot(creature);
    FormationNode *node, *head, *at;
    int index;

    if (slot < 0)
        return 0;
    node = &formation_nodes[slot];
    if (node->creature != creature) {
        node->creature = creature;
    } else if (node->prev) {
        /* already in a list: unlink (verified: next is not tested, as the original) */
        node->prev->next = node->next;
        node->next->prev = node->prev;
    } else {
        /* the head of its list */
        int led = formation_index_of(creature);
        if (led >= 0) {
            if (node->next) {
                formation_rows[led].members = node->next;
                node->next->prev = 0;
            } else {
                formation_rows[led].members = 0;
            }
        }
    }
    index = creature->formation_index;
    if ((unsigned int)index >= 32)
        return 0;
    head = formation_rows[index].members;
    if (!head) {
        formation_rows[index].members = node;
        node->rank = 0;
        node->prev = 0;
        node->next = 0;
    } else if (head->rank > 0) {
        formation_rows[index].members = node;
        node->next = head;
        node->rank = 0;
        node->prev = 0;
    } else {
        at = head;
        while (at->next && at->next->rank == at->rank + 1)
            at = at->next;
        node->prev = at;
        node->rank = at->rank + 1;
        node->next = at->next;
        if (at->next)
            at->next->prev = node;
        at->next = node;
    }
    creature->move_target.x = -1001.0f;
    creature->move_target.y = -1001.0f;
    creature->move_target.z = -1001.0f;
    return 1;
}
