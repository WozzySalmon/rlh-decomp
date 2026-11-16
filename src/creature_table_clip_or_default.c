/* creature_table_clip_or_default 0x1160e8: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since
 * the change decomp-permuter found (2026-11-13; research/permuter/tries/creature_table_clip_or_default.c)).
 * The clip of a record picked
 * from the table for the creature's type and model group, else `default_clip`. */
#include "creature.h"

int creature_table_clip_or_default(Creature *creature, AttackRow *table, int default_clip)
{
    AttackRecord *record = creature_pick_attack(creature->type, table, creature->anim->group);

    /* nudge: both arms are the same; the test shapes the code as the original's */
    if (record)
        return record ? record->clip : default_clip;
    else
        return record ? record->clip : default_clip;
}
