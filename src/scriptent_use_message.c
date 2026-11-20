/* scriptent_use_message 0x102460: byte for byte the original's (match_check.py: MATCH, 2026-11-20, in plain C: the
 * VU0 blocks are u_long128 locals filled through a float pointer, as in npc_distance_at_least, and the VU0 asm
 * leaves $2 off its clobbers).
 * The forced match's notes: the 0x12
 * arm as a positive if with braces (not a negative early return), which keeps it a block of its own and drops a0
 * from reorg's live set at the shared return 1, so the cone branch's slot takes a0 = actor as the original does.
 * The "use" entity's message handler.
 * 0x2c (the player uses it): when armed (state 1) and needing a use, with
 * the right user type, its two flags set and its blocking flag clear, and
 * the user within range and in view, it sends itself message 0x29 (fire),
 * sets its output flag and clears the other. 0x2e sets its position, 0x2f
 * its matrix rows, 0x12 deletes it. Returns 1 when handled, 0 otherwise. */
#include "scriptent.h"
#include "cone.h"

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

/* One matrix row copied member by member, the way the original writes each of the three (verified: the compare
 * shows the destination row's address in a register for its last two words and the source row's the same). */
static __inline__ void scriptent_copy_row(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

int scriptent_use_message(Actor *actor, int sender_arg, int message, void *data, void *data2)
{
    ScriptEntData *d = SCRIPTENT(actor);
    Actor *sender = (Actor *)sender_arg;
    float *v = (float *)data;

    if (message == 0x2c) {
        RwV3d a, b;
        RwV3d *p, *q;
        float dist;

        if (ACTOR_STATE(actor) != 1 || !d->needs_use)
            return 1;
        if (actor->type != 0 && d->user_type != sender->type)
            return 1;
        if (!trigger_get(d->flag_a) || !trigger_get(d->flag_b) || trigger_get(d->flag_blocked))
            return 1;
        p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        a.x = p->x; a.y = p->y; a.z = p->z;
        q = sender->attach ? actor_target_position(sender->attach) : &sender->pos;
        b.x = q->x; b.y = q->y; b.z = q->z;
        dist = scriptent_distance(&a, &b);
        if (d->range != 0.0f && !(dist <= d->range))
            return 1;
        if (actor_in_view_cone(sender, actor, (float)d->cone, 0)) {
            actor_send_message(actor, 0, 0x29, 0, 0);
            trigger_set(d->output_set, 1);
            trigger_set(d->output_clear, 0);
        }
        return 1;
    }
    if (message == 0x2e) {
        RwV3d *pos = &actor->pos;

        pos->x = v[0];
        actor->flags |= ACTOR_MOVED;
        pos->y = v[1];
        pos->z = v[2];
        return 1;
    }
    if (message == 0x2f) {
        RwMatrix *m = (RwMatrix *)data;

        scriptent_copy_row(&actor->right, &m->right);
        scriptent_copy_row(&actor->up, &m->up);
        scriptent_copy_row(&actor->forward, &m->at);
        return 1;
    }
    /* The positive test with braces (not `if (message != 0x12) return 0;`) is what the original's
     * reassociation needs: it keeps the 0x12 arm a block of its own, so reorg's live set at the shared
     * `return 1` (`li v0,1`, reached by the 0x2c arm's cone test) does not pick up a0 from the register
     * note that actor_delete's `a0 = s0` delay slot leaves in the block before it; with the negative form
     * that a0 is live there and reorg takes `a1 = 0` for the cone branch's slot instead of `a0 = actor`. */
    if (message == MSG_DELETE) {
        actor_delete(actor);
        return 1;
    }
    return 0;
}
