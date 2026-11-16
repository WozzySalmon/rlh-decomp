/* formation_leave 0x126760: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the index is read and
 * written through the +0x168 data block (`data[50]`, no index local, so the row offset is rebuilt the second
 * time), the row->members test is written `node ==` for the original's operand order, and the four final stores
 * are in the one source order that emits the original's sequence).
 * Takes the creature out of its formation's member list, frees its node and sets its formation index to -1.
 * The index is read and written through the +0x168 data block (its word at +0xc8), not as a Creature field: the
 * original addresses it as 200(a3) off a built base (inferred from the words). The four final stores are written in
 * the one order of the 24 that emits the original's: the index, the member, next, then prev (verified: the
 * rest emits them in another order). */
#include "creature.h"

void formation_leave(Creature *creature)
{
    int *data = &creature->template_model;   /* +0x168: the data block; formation_index is its word at +0xc8 */
    FormationNode *node;

    if ((unsigned int)data[50] >= 32)
        return;
    for (node = formation_rows[data[50]].members; node; node = node->next) {
        if (node->creature == creature)
            break;
    }
    if (!node)
        return;
    if (node->prev)
        node->prev->next = node->next;
    if (node->next)
        node->next->prev = node->prev;
    if (node == formation_rows[data[50]].members)
        formation_rows[data[50]].members = node->next;
    data[50] = -1;
    node->creature = 0;
    node->next = 0;
    node->prev = 0;
}
