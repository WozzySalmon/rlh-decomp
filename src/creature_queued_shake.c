/* creature_queued_shake 0x115ab0: plays the camera shake queued for a
 * creature, frees its slot and clears its flag; nothing queued: nothing. */
#include "creature.h"
#include "camera.h"

void creature_queued_shake(Creature *creature)
{
    int i;
    ShakeSlot *slot;

    for (i = 0; i < 4; i++)
        if (creature_shake_slots[i].creature == creature)
            break;
    if (i == 4)
        return;
    slot = &creature_shake_slots[i];
    camera_shake(&game_camera, slot->a, slot->b, slot->c, slot->d);
    creature->flags2 &= ~CREATURE2_SHAKE_QUEUED;
    slot->creature = 0;
}
