/* creature_target_valid 0x117a88: byte for byte the original's (match_check.py: MATCH, 2026-11-21, in plain C: the
 * VU0 distance is written out with maths.h's VU0_DISTANCE_T8_V0 on an aligned float[8] among the locals, every write
 * in bounds; before, it wrote the second point past the end of a 16-byte block).
 * The forced match's
 * notes: the VU0 distance copies its two operands into two u_long128 blocks through a float pointer, so the
 * caller's position copies are read back from their slots, and the caller's armour record goes through a local
 * pointer.
 * Whether the creature may keep `target`:
 * it exists and is alive, is not flagged 0x1000001, and is within the
 * armour record's near range (word +0x14) or its sight range (word +0x1c)
 * scaled by the target's reply to message 0x39 (inferred: visibility).
 * A creature with ai_flags & 0x11 accepts any live target. */
#include "creature.h"


int creature_target_valid(Creature *creature, Actor *target)
{
    RwV3d from, to;
    float t[8] __attribute__((aligned(16)));
    RwV3d *p;
    float dist, sight, reply, near;
    ActorArmor *armor;

    if (target == 0 || ACTOR_HEALTH(target) <= 0)
        return 0;
    if (target->flags & 0x1000001)
        return 0;
    if (creature->ai_flags & 0x11)
        return 1;
    p = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
    from.x = p->x; from.y = p->y; from.z = p->z;
    p = target->attach ? actor_target_position(target->attach) : &target->pos;
    to.x = p->x; to.y = p->y; to.z = p->z;
    VU0_DISTANCE_T8_V0(dist, t, from, to);
    *(int *)&reply = 0;
    armor = creature->armor;
    sight = (float)(unsigned int)armor->far_range;
    actor_send_message(target, (Actor *)creature, MSG_MOVE_SPEED, (int)&reply, 0);
    sight = sight * reply;
    armor = creature->armor;
    near = (float)(unsigned int)armor->near_range;
    if (dist <= near || dist <= sight)
        return 1;
    return 0;
}
