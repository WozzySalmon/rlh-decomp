/* creature_target_valid 0x117a88: byte for byte the original's (match_check.py: MATCH, 2026-11-20, in plain C: the
 * VU0 blocks are u_long128 locals filled through a float pointer, as in npc_distance_at_least).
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

/* The VU0 distance as this file inlines it (as npc_distance_at_least): the two points in two 16-byte blocks,
 * u_long128 locals (maths.h) filled through a float pointer to the first, the second point at pa[4]. GCC can't
 * fold that pointer onto sp, so the stores go through it and the caller's copies are read back from their stack
 * slots, as in the original. */
static __inline__ float creature_distance(RwV3d *a, RwV3d *b)
{
    u_long128 va, vb;
    float *pa;
    float r;

    pa = (float *)&va;
    pa[0] = a->x; pa[1] = a->y; pa[2] = a->z;
    pa[4] = b->x; pa[5] = b->y; pa[6] = b->z;
    __asm__ __volatile__(
        "lqc2 $vf4, 0(%1)\n\t"
        "lqc2 $vf5, 0(%2)\n\t"
        "vsub.xyz $vf5, $vf5, $vf4\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 $2, $vi22\n\t"
        "mtc1 $2, %0"
        : "=f"(r) : "r"(pa), "r"((float *)&vb) : "$2", "memory");
    return r;
}

int creature_target_valid(Creature *creature, Actor *target)
{
    RwV3d from, to;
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
    dist = creature_distance(&from, &to);
    *(int *)&reply = 0;
    armor = creature->armor;
    sight = (float)(unsigned int)armor->field_1c;
    actor_send_message(target, (Actor *)creature, MSG_MOVE_SPEED, (int)&reply, 0);
    sight = sight * reply;
    armor = creature->armor;
    near = (float)(unsigned int)armor->field_14;
    if (dist <= near || dist <= sight)
        return 1;
    return 0;
}
