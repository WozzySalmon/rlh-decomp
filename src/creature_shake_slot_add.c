/* creature_shake_slot_add 0x115a10: Queues a camera shake for a creature in the slot it already holds, else in the
 * last free one; none free: lost.
 * The creature's flag says one waits (creature_queued_shake plays it).
 * Written this way to match: storing every field through its own creature_shake_slots[i] index gives the original's
 * separate address computations and daddu copies. */
#include "creature.h"

void creature_shake_slot_add(Creature *creature, float a, float b, float c, float d)
{
    int empty = 4;
    int i;

    for (i = 0; i < 4; i++) {
        if (creature_shake_slots[i].creature == creature)
            break;
        if (creature_shake_slots[i].creature == 0)
            empty = i;
    }
    if (i == 4)
        i = empty;
    if (i == 4)
        return;
    creature->flags2 |= CREATURE2_SHAKE_QUEUED;

    creature_shake_slots[i].a = a;
    creature_shake_slots[i].b = b;
    creature_shake_slots[i].c = c;
    creature_shake_slots[i].creature = creature;
    creature_shake_slots[i].d = d;
}
