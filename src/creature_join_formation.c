/* creature_join_formation 0x126280: byte for byte the original's (match_check.py: MATCH, 2026-11-13, the formation
 * index is read through the +0x168 data block (data[50]), the first test is written with the chain as its then arm
 * (which gives the original's bnel into the delay-slot store), the insertion is one at pointer with no head local,
 * and the move target is copied through a local vector via a pointer kept live by a dead store).
 * Puts the creature in its formation's member list (a free node of the 64): out of any list it was in, in rank
 * order after the run of consecutive ranks from the head; 0 when no node is free or its formation index is out of
 * range. */
#include "creature_update.h"
#include "creature.h"

int creature_join_formation(Creature *creature)
{
    int *data = &creature->template_model;   /* +0x168: the data block; the formation index is its word at +0xc8 */
    int slot = formation_free_slot(creature);
    FormationNode *node, *at;
    RwV3d far;
    RwV3d *to;
    int index;

    if (slot < 0)
        return 0;
    node = &formation_nodes[slot];
    if (node->creature == creature) {
        if (node->prev) {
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
    } else {
        node->creature = creature;
    }
    index = data[50];
    if ((unsigned int)index >= 32)
        return 0;
    if (!formation_rows[index].members) {
        formation_rows[index].members = node;
        node->prev = 0;
        node->next = 0;
        node->rank = 0;
    } else {
        at = formation_rows[index].members;
        if (at->rank > 0) {
            formation_rows[index].members = node;
            node->next = at;
            node->prev = 0;
            node->rank = 0;
        } else {
            while (at->next && at->rank + 1 == at->next->rank)
                at = at->next;
            node->prev = at;
            node->rank = at->rank + 1;
            node->next = at->next;
            if (at->next)
                at->next->prev = node;
            at->next = node;
        }
    }
    /* The move target's base is kept in one register to the end of the function (verified: the original's
     * a3, set again on every path into this tail), so its member copies are written through `to` and the
     * dead store after them keeps it live: without that store the last member is copied from the constant
     * instead of through the stack, 10 words off. */
    to = &creature->move_target;
    far.x = -1001.0f;
    far.y = -1001.0f;
    far.z = -1001.0f;
    to->x = far.x;
    to->y = far.y;
    to->z = far.z;
    to = 0;
    return 1;
}
