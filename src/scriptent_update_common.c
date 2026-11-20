/* scriptent_update_common 0x102748: byte for byte the original's (match_check.py: MATCH, 2026-11-20, in plain C:
 * the VU0 blocks are u_long128 locals filled through a float pointer, as in npc_distance_at_least, and the VU0 asm
 * leaves $2 off its clobbers).
 * The VU0 distance fills two u_long128 blocks through a float pointer, so the actor position copies are read
 * back from their stack slots, and each position reaches its copy through a local pointer.
 * The common update of the script entities that need no use message (needs_use clear): when armed (state 1) and
 * its flags allow, and either it has no range or the controlled actor has its user type and is within range, it
 * sends itself message 0x29 (fire), sets its output flag and clears the other. */
#include "scriptent.h"

/* The VU0 distance as this file inlines it (as npc_distance_at_least): the two points in two 16-byte blocks,
 * u_long128 locals (maths.h) filled through a float pointer to the first, the second point at pa[4]. GCC can't
 * fold that pointer onto sp, so the stores go through it and the caller's copies are read back from their stack
 * slots, as in the original. */
static __inline__ float scriptent_distance(RwV3d *a, RwV3d *b)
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
