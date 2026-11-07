/* creature_pick_idle_fidget 0x116128: outside cinematic mode, above 80 on a
 * draw of 0..100, a fidget clip from the table for the creature; else 0. */
#include "creature.h"
#include "rand.h"
#include "camera_actor.h"

int creature_pick_idle_fidget(Creature *creature, AttackRow *table)
{
    AttackRecord *record;

    if (cinematic_mode_get() != 0)
        return 0;
    if (rand_int_range(0, 100) <= 80)
        return 0;
    record = creature_pick_attack(creature->type, table, creature->anim->group);
    return record ? record->clip : 0;
}
