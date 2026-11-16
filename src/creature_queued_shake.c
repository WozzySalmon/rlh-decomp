/* creature_queued_shake 0x115ab0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the four
 * camera_shake arguments are written as creature_shake_slots[i].a..d each time: GCC 2.9 does not merge the four
 * slot addresses, which gives the original's copies of it to v1/a1/a2 and its base in s1).
 * Plays the camera shake queued for a
 * creature, frees its slot and clears its flag; nothing queued: nothing. */
#include "creature.h"
#include "camera.h"

void creature_queued_shake(Creature *creature)
{
    int i;

    for (i = 0; i < 4; i++)
        if (creature_shake_slots[i].creature == creature)
            break;
    if (i == 4)
        return;
    camera_shake(&game_camera, creature_shake_slots[i].a, creature_shake_slots[i].b,
                 creature_shake_slots[i].c, creature_shake_slots[i].d);
    creature->flags2 &= ~CREATURE2_SHAKE_QUEUED;
    creature_shake_slots[i].creature = 0;
}
