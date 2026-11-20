/* npc_engage_unarmed 0x1352a8: byte for byte the original's (match_check.py: MATCH, 2026-11-20, in plain C: the
 * VU0 blocks are u_long128 locals filled through a float pointer, as in npc_distance_at_least, and the VU0 asm
 * leaves $2 off its clobbers).
 * The forced match's notes: the
 * VU0 distance copies its operands into two u_long128 blocks through a float pointer (as scriptent_update_common
 * does) with per-field position copies, and the stuck timer is read off the data block base (ACTOR_DATA).
 * An unarmed character's engage state. Finds a target (class 4, 360 degrees, within 999.9; none:
 * NPC_STATE_IDLE). Stuck against a wall (flags2 0x100000) for 3 s it goes idle and to NPC_STATE_IDLE;
 * otherwise the stuck timer is cleared unless flags2 0x20000. Asks itself (message 0x39) for a float: if
 * the target is nearer than 7 (5 when the answer
 * is under 1) it keeps away from it; else it starts idle when the answer is 1 or more and closes in on the target
 * (radius 1), going idle once it has arrived. */
#include "npc.h"
#include "cone.h"
#include "path.h"

/* The VU0 distance as this file inlines it (as npc_distance_at_least): the two points in two 16-byte blocks,
 * u_long128 locals (maths.h) filled through a float pointer to the first, the second point at pa[4]. GCC can't
 * fold that pointer onto sp, so the stores go through it and the caller's copies are read back from their stack
 * slots, as in the original. */
static __inline__ float npc_unarmed_distance(RwV3d *a, RwV3d *b)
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

void npc_engage_unarmed(Actor *actor)
{
    char *d = ACTOR_DATA(actor);   /* the original builds this base (addiu s1,s0,360); the stuck timer is Npc.stuck_timer (+0x230 = d + 200) */
    Npc *npc = (Npc *)actor;
    Actor *target = actor_find_target(actor, 4, 0, 17, 360.0f, 999.9f);
    RwV3d me, there, a, b;
    RwV3d *p, *q;
    float answer;
    float keep;
    float distance;

    if (target == 0) {
        npc->state = NPC_STATE_IDLE;
        return;
    }
    p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    me.x = p->x; me.y = p->y; me.z = p->z;
    q = target->attach ? actor_target_position(target->attach) : &target->pos;
    there.x = q->x; there.y = q->y; there.z = q->z;
    if (actor->flags2 & 0x100000) {
        *(float *)(d + 200) += FRAME_TIME;
        if (3.0f < *(float *)(d + 200)) {
            actor_start_idle(actor);
            *(float *)(d + 200) = 0.0f;
            npc->state = NPC_STATE_IDLE;
            return;
        }
    } else if (!(actor->flags2 & 0x20000)) {
        *(float *)(d + 200) = 0.0f;
    }
    a.x = me.x; a.y = me.y; a.z = me.z;
    b.x = there.x; b.y = there.y; b.z = there.z;
    distance = npc_unarmed_distance(&a, &b);
    actor_send_message(actor, 0, MSG_MOVE_SPEED, (int)&answer, 0);
    keep = 7.0f;
    if (answer < 1.0f)
        keep = 5.0f;
    if (distance < keep) {
        actor_keep_away(actor, &there, keep);
        return;
    }
    if (1.0f <= answer)
        actor_start_idle(actor);
    if (actor_close_in_on_target(actor, target, 1.0f, 0.0f, 0))
        actor_start_idle(actor);
}
