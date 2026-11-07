/* creature_table_clip_or_default 0x1160e8: the clip of a record picked
 * from the table for the creature's type and model group, else `default_clip`. */
#include "creature.h"

int creature_table_clip_or_default(Creature *creature, AttackRow *table, int default_clip)
{
    AttackRecord *record = creature_pick_attack(creature->type, table, creature->anim->group);

    return record ? record->clip : default_clip;
}
