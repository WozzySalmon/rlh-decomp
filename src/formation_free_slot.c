/* formation_free_slot 0x125f98: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the loop is
 * a while whose test reads the table, so jump.c's duplicated exit test marks the table's high half as a loop-test
 * register and cse's cse_set_around_loop copies it in the entry block).
 * Finds the member node (of 64) already holding the creature, else the first free
 * one; -1 when none. Verified: at i == 64 the original reads the word past the table (formation_nodes[64])
 * before deciding, as this code does. */
#include "creature.h"

int formation_free_slot(Creature *creature)
{
    int first_free = -1;
    int i = 0;
    FormationNode *tail;

    while (i < 64 && formation_nodes[i].creature != creature) {
        if (formation_nodes[i].creature == 0 && first_free < 0)
            first_free = i;
        i++;
    }
    tail = &formation_nodes[i];
    return tail->creature == creature ? i : first_free;
}
