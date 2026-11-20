/* scriptent_update_common 0x102748: UNCHECKED (match_check.py: NO MATCH, 61 words differ, ours 107 words, original
 * 110; the first vector is read through other registers where the original copies it to a0 first, and the floats
 * after it move (3 words shorter; the pattern of npc_distance_at_least); 2026-11-20: was a forced match, its
 * register pin dropped by the owner's rule of 2026-11-19). The forced match's notes: the VU0 distance fills one
 * aligned float[8] through a pinned pointer, so the actor position copies are read back from their stack slots,
 * and each position reaches its copy through a local pointer.
 * The common update of the script entities that need no use message (needs_use clear): when armed (state 1) and
 * its flags allow, and either it has no range or the controlled actor has its user type and is within range, it
 * sends itself message 0x29 (fire), sets its output flag and clears the other. */
#include "scriptent.h"

/* The VU0 distance as this file inlines it (verified: the words are the original's): one 16-byte-aligned
 * float[8], the operands copied into it through a pinned pointer, so the caller's position copies are read
 * back out of their stack slots instead of forwarded, and the stores base off the first vector's address
 * (4(v0), 16(v0), 20(v0), 24(v0)); the root's bits through v0 and the operands' addresses in registers. */
static __inline__ float scriptent_distance(RwV3d *a, RwV3d *b)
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

void scriptent_update_common(Actor *actor)
{
    ScriptEntData *d = SCRIPTENT(actor);
    RwV3d a, b;
    RwV3d *p, *q;
    int fire;

    if (ACTOR_STATE(actor) != SCRIPTENT_READY)
        return;
    if (!trigger_get(d->flag_a) || !trigger_get(d->flag_b) || trigger_get(d->flag_blocked))
        return;
    fire = (d->needs_use == 0);
    if (d->range != 0.0f) {
        if (d->needs_use == 0 && d->user_type == controlled_actor->type) {
            p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
            a.x = p->x; a.y = p->y; a.z = p->z;
            q = controlled_actor->attach ? actor_target_position(controlled_actor->attach) : &controlled_actor->pos;
            b.x = q->x; b.y = q->y; b.z = q->z;
            fire = scriptent_distance(&a, &b) <= d->range;
        } else {
            fire = 0;
        }
    }
    if (fire) {
        actor_send_message(actor, 0, 0x29, 0, 0);
        trigger_set(d->output_set, 1);
        trigger_set(d->output_clear, 0);
    }
}
