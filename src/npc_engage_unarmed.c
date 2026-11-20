/* npc_engage_unarmed 0x1352a8: UNCHECKED (match_check.py: NO MATCH, 81 words differ, ours 154 words, original 158;
 * the first actor's position pointer is read through other registers where the original copies it to a0 first, and
 * the floats and stack slots after it move (4 words shorter; the pattern of npc_distance_at_least); 2026-11-20:
 * was a forced match, its register pin dropped by the owner's rule of 2026-11-19). The forced match's notes: the
 * VU0 distance copies its operands into one aligned float[8] through a pinned pointer (as scriptent_update_common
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

/* The VU0 distance as scriptent_update_common inlines it: one aligned float[8], the operands copied in through a
 * pinned pointer, so the caller's position copies are read back from their slots. */
static __inline__ float npc_unarmed_distance(RwV3d *a, RwV3d *b)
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
