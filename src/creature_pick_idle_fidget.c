/* creature_pick_idle_fidget 0x116128: byte for byte the original's (match_check.py: MATCH, 2026-11-15, since the
 * picked clip goes through an address-taken local and is read back from it (nudge: the original loads it straight
 * into v0)).
 * Outside cinematic mode, above 80 on a draw of 0..100, a fidget clip from the table for the creature; else 0. */
#include "creature.h"
#include "rand.h"
#include "camera_actor.h"

int creature_pick_idle_fidget(Creature *creature, AttackRow *table)
{
    AttackRecord *record;
    int clip;

    if (cinematic_mode_get() != 0)
        return 0;
    if (rand_int_range(0, 100) <= 80)
        return 0;
    record = creature_pick_attack(creature->type, table, creature->anim->group);
    /* nudge: the clip goes through a local whose address is taken, and is read back from it; written as
       `return record ? record->clip : 0` GCC keeps the clip in v1 and copies it to v0, where the original
       branches likely on the null test (+0x50) and loads the clip straight into v0 (+0x58) */
    clip = record ? record->clip : 0;
    return *(&clip);
}
