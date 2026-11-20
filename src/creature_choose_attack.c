/* creature_choose_attack 0x116368: UNCHECKED (match_check.py: NO MATCH, 34 words differ, ours 265 words, original
 * 265; 2026-11-20: the VU0 blocks are u_long128 locals filled through a float pointer, as in
 * npc_distance_at_least, and the VU0 asm leaves $2 off its clobbers (was 192 words off)).
 * The forced match's notes: the pick
 * result is kept as the record pointer through the shared pick call, the cache store uses the raw pick value, the
 * damage block evaluates the scale conversion before reading the record and reads the record into the conversion
 * call's delay slot, and the two post-pick gotos keep the drop block's store and record clear in the original's
 * order.
 * Picks the attack record the creature
 * will use on `target` into attack_cache (cleared first), by the target's
 * health, the distance to it and the type's AI flags; the tables are the
 * attack rows at 0x2b4900 / 0x2b49d0 (target nearly dead / answering message
 * 0x71), 0x2b47b8, 0x2b4578, 0x2b3e30 and the fallback 0x2b43e8. */
#include "creature.h"
#include "maths.h"
#include "system.h"

#define D(type, off) (*(type *)(data + (off)))

/* The VU0 distance as this file inlines it (as npc_distance_at_least): the two points in two 16-byte blocks,
 * u_long128 locals (maths.h) filled through a float pointer to the first, the second point at pa[4]. GCC can't
 * fold that pointer onto sp, so the stores go through it and the caller's copies are read back from their stack
 * slots, as in the original. */
static __inline__ float target_distance(RwV3d *a, RwV3d *b)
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
        : "=f"(r) : "r"(pa), "r"((float *)&vb) : "memory");
    return r;
}

void creature_choose_attack(Creature *creature, Actor *target)
{
    char *data = ACTOR_DATA(creature);
    AttackRecord *rec;
    AiRecord *ai;
    AiInfo *info;
    RwV3d a, b, *ps, *pt;
    AttackRecord *p;   /* the raw pick, kept in v0 for the cache store */
    int ok_ranged, fallback_ok, answer;
    int ans;
    float dist, range, damage, reply;

    D(int, 0x5c) = 0;                          /* attack_cache */
    if (ACTOR_HEALTH(target) < 2) {
        D(int, 0x5c) = (int)creature_pick_attack(creature->type, creature_attacks_low_health, creature->anim->group);
        if (D(int, 0x5c) != 0)
            return;
        goto fallback;
    }
    actor_send_message(target, (Actor *)creature, 0x71, (int)&answer, 0);
    ans = answer;
    if (ans != 0)
        D(int, 0x5c) = (int)creature_pick_attack(creature->type, creature_attacks_msg71, creature->anim->group);
    rec = (AttackRecord *)D(int, 0x5c);
    if (rec != 0)
        return;
    ai = D(AiRecord *, 0xe4);                  /* link */
    if (ai == 0) {
        if (creature->anim == 0)
            return;
        ai = creature_ai_record(creature->type, creature->anim->group);
        D(AiRecord *, 0xe4) = ai;
    }
    info = ai->info;
    ps = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
    a.x = ps->x; a.y = ps->y; a.z = ps->z;
    pt = target->attach ? actor_target_position(target->attach) : &target->pos;
    b.x = pt->x; b.y = pt->y; b.z = pt->z;
    dist = target_distance(&a, &b);
    range = (creature->type == 58) ? 0.0f : (((int)info->flags < 0) ? 5.0f : 2.0f);
    ok_ranged = !((D(unsigned int, 0xd0) >> 13) & 1);
    if (creature->type == 31 && !ok_ranged)
        ok_ranged = !((D(unsigned int, 0xd0) >> 14) & 1);
    fallback_ok = !((D(unsigned int, 0xd0) >> 12) & 1);
    if ((creature->flags & 0x40000) && (info->flags & 8)) {
        if (dist > 5.0f && (info->flags & 2))
            D(int, 0x5c) = (int)creature_pick_attack(creature->type, creature_attacks_ranged, creature->anim->group);
        if (D(int, 0x5c) != 0)
            return;
        p = creature_pick_attack(creature->type, creature_attacks_far, creature->anim->group);
        D(int, 0x5c) = (int)p;
        rec = p;
        goto chosen;
    } else if ((info->flags & 2) && D(Actor *, 0x74) && range < dist && ok_ranged) {   /* weapon */
        p = creature_pick_attack(creature->type, creature_attacks_ranged, creature->anim->group);
        D(int, 0x5c) = (int)p;
        rec = p;
        goto chosen;
    } else if ((info->flags & 4) && dist > 5.0f) {
        D(int, 0x5c) = (int)creature_pick_attack(creature->type, creature_attacks_approach, creature->anim->group);
        if (D(int, 0x5c) == 0)
            goto no_attack;
        {
            reply = 0.0f;
            actor_send_message(target, (Actor *)creature, 0x39, (int)&reply, 0);
            {
                double sc;
                rec = (AttackRecord *)D(int, 0x5c);
                sc = fptodp(*(float *)((char *)creature + 20));
                damage = ((float *)rec)[2];
                if (dpcmp(sc, 1e-6) > 0)
                    damage *= creature->model_scale;
            }
            if (dist <= damage && reply < 2.0f) {
                D(int, 0x5c) = 0;
                rec = 0;
            }
            goto chosen;
        }
    }
    rec = (AttackRecord *)D(int, 0x5c);
chosen:
    if (rec != 0)
        return;
no_attack:
    if (!(info->flags & 1) || !fallback_ok)
        return;
fallback:
    D(int, 0x5c) = (int)creature_pick_attack(creature->type, creature_attacks_fallback, creature->anim->group);
    return;
}
