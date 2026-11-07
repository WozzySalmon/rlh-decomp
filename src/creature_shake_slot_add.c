/* creature_shake_slot_add 0x115a10: queues a camera shake for a creature
 * in the slot it already holds, else in the last free one; none free: lost.
 * The creature's flag says one waits (creature_queued_shake plays it). */
#include "creature.h"

void creature_shake_slot_add(Creature *creature, float a, float b, float c, float d)
{
    int i, empty = 4;
    ShakeSlot *slot;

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
    slot = &creature_shake_slots[i];
    slot->a = a;
    slot->b = b;
    slot->c = c;
    slot->creature = creature;
    slot->d = d;
}
