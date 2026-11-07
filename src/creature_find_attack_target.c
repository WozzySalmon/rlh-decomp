/* creature_find_attack_target 0x1176a0: looks for a target (actor_find_target,
 * class 3, within the type record's angle and 1000.4 units) when the type
 * record has a near or sight range, drops candidates its type may not
 * attack, and hands the result to creature_attack_target. 0 and no target
 * when the record has no range. */
#include "creature.h"

Actor *actor_find_target(Creature *creature, int cls, Actor *prefer, int flag, float angle, float range);   /* 0x196048 */

int creature_find_attack_target(Creature *creature)
{
    ActorArmor *rec = creature->armor;
    Actor *found;
    int type;

    if (rec->field_14 == 0 && rec->field_1c == 0) {
        creature->target = 0;
        return 0;
    }
    found = actor_find_target(creature, 3, 0, ACTOR_FIELD(creature->link->actor, int, 0x14), rec->field_20, 1000.4f);
    type = creature->type;
    if (found) {
        if (type == 25 && found->type != 1 && found->type != 0xc)
            found = 0;
        if (found && !(found->flags2 & 0x40) && type != 25)
            found = 0;
    }
    return creature_attack_target(creature, found);
}
