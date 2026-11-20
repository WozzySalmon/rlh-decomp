/* creature_target_valid 0x117a88: UNCHECKED (match_check.py: NO MATCH, 90 words differ, ours 125 words, original
 * 128; the first actor's position pointer is read through other registers where the original reaches it through
 * v1, and the floats and stack slots after it move (3 words shorter; the pattern of npc_distance_at_least);
 * 2026-11-20: was a forced match, its register pin dropped by the owner's rule of 2026-11-19). The forced match's
 * notes: the VU0 distance copies its two operands into one aligned float[8] through a pinned pointer, so the
 * caller's position copies are read back from their slots, and the caller's armour record goes through a local
 * pointer.
 * Whether the creature may keep `target`:
 * it exists and is alive, is not flagged 0x1000001, and is within the
 * armour record's near range (word +0x14) or its sight range (word +0x1c)
 * scaled by the target's reply to message 0x39 (inferred: visibility).
 * A creature with ai_flags & 0x11 accepts any live target. */
#include "creature.h"

/* The VU0 distance as this file inlines it (verified: the words are the original's): one 16-byte-aligned
 * float[8], the operands copied into it through a pinned pointer, so the caller's position copies are read
 * back out of their stack slots instead of forwarded, and the stores base off the first vector's address
 * (4(v1), 16(v1), 20(v1), 24(v1)); the root's bits through v0 and the operands' addresses in registers. */
static __inline__ float creature_distance(RwV3d *a, RwV3d *b)
{
    float v[8] __attribute__((aligned(16)));
    float *pa;
    float r;

    pa = v;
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
        : "=f"(r) : "r"(pa), "r"(v + 4) : "$2", "memory");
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
