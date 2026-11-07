/* creature_target_valid 0x117a88: whether the creature may keep `target`:
 * it exists and is alive, is not flagged 0x1000001, and is within the
 * armour record's near range (word +0x14) or its sight range (word +0x1c)
 * scaled by the target's reply to message 0x39 (inferred: visibility).
 * A creature with ai_flags & 0x11 accepts any live target. */
#include "creature.h"

int creature_target_valid(Creature *creature, Actor *target)
{
    RwV3d from, to;
    RwV3d *p;
    float dist, sight, reply, near;

    if (target == 0 || ACTOR_HEALTH(target) <= 0)
        return 0;
    if (target->flags & 0x1000001)
        return 0;
    if (creature->ai_flags & 0x11)
        return 1;
    p = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
    from = *p;
    p = target->attach ? actor_target_position(target->attach) : &target->pos;
    to = *p;
    dist = vu0_distance(&from, &to);
    sight = (float)(unsigned int)creature->armor->field_1c;
    *(int *)&reply = 0;
    actor_send_message(target, (Actor *)creature, 57, (int)&reply, 0);
    sight = sight * reply;
    near = (float)(unsigned int)creature->armor->field_14;
    if (dist <= near)
        return 1;
    if (dist <= sight)
        return 1;
    return 0;
}
