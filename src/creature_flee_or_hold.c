/* creature_flee_or_hold 0x119310: UNCHECKED (match_check.py: NO MATCH, 2 words differ, ours 133 words, original
 * 133; the VU0 block's result is read into a0 where the original uses v0; 2026-11-20: was a forced match, its two
 * register pins dropped by the owner's rule of 2026-11-19). The forced match's notes: the distance's two aligned
 * copies are one 32-byte array filled through one pointer, the kind data base is built once (ACTOR_DATA), here and
 * there use separate pointer locals, and a compiler nudge pins the first copy pointer and the VU0 result register
 * to v0.
 * The behaviour of a creature that keeps
 * its distance from a target. Looks for a target (any direction, within
 * 999.9, flag 1); with none it takes CREATURE_STATE_IDLE. If the AI record's flags
 * have bit 31 (negative), and the target is nearer than 12 (10 when the
 * creature's message 0x39 answer is under 1.0) it keeps away from it
 * (actor_keep_away, distance from the target's position) and returns; at
 * an answer of 1.0 or more it goes idle first. Otherwise it closes in on
 * the target (radius 1.0, mode 0) and goes idle once that returns
 * nonzero (verified; the answer word is read as the original leaves it). */
#include "creature_update.h"
#include "cone.h"

void creature_flee_or_hold(Creature *creature)
{
    Actor *actor = (Actor *)creature;
    char *d = ACTOR_DATA(actor);
    AiInfo *info;
    Actor *target;
    RwV3d here, there, *p, *q;
    RwV3d ca __attribute__((aligned(16))), cb __attribute__((aligned(16)));
    float answer, range, distance;
    float v[8] __attribute__((aligned(16)));
    /* The VU0 block is written out here because the original's copies are 32 bytes from one base (pa), which the
     * shared vu0_distance helpers can't give. The original fills the copies through v0 and reads the result into
     * v0 (it pinned pa and tmp there until 2026-11-20). */
    float *pa;
    int tmp;
    float *pb;

    target = actor_find_target(actor, 3, 0, 1, 360.0f, 999.9f);
    info = (*(AiRecord **)(d + 228))->info;
    if (!target) {
        creature->state = CREATURE_STATE_IDLE;
        return;
    }
    p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    here.x = p->x; here.y = p->y; here.z = p->z;
    q = target->attach ? actor_target_position(target->attach) : &target->pos;
    there.x = q->x; there.y = q->y; there.z = q->z;
    if ((int)info->flags < 0) {
        ca.x = here.x; ca.y = here.y; ca.z = here.z;
        cb.x = there.x; cb.y = there.y; cb.z = there.z;
        pa = v;
        pa[0] = ca.x; pa[1] = ca.y; pa[2] = ca.z;
        pa[4] = cb.x; pa[5] = cb.y; pa[6] = cb.z;
        pb = pa + 4;
        __asm__ __volatile__(
            "lqc2 $vf4, 0(%2)\n\t"
            "lqc2 $vf5, 0(%3)\n\t"
            "vsub.xyz $vf5, $vf5, $vf4\n\t"
            "vmul.xyz $vf4, $vf5, $vf5\n\t"
            "vaddy.x $vf4, $vf4, $vf4\n\t"
            "vaddz.x $vf4, $vf4, $vf4\n\t"
            "vsqrt Q, $vf4x\n\t"
            "vwaitq\n\t"
            "cfc2 %1, $vi22\n\t"
            "mtc1 %1, %0"
            : "=f"(distance), "=r"(tmp) : "r"(pa), "r"(pb) : "memory");
        actor_send_message(actor, 0, MSG_MOVE_SPEED, (int)&answer, 0);
        range = 12.0f;
        if (answer < 1.0f)
            range = 10.0f;
        if (distance < range) {
            actor_keep_away(actor, &there, range);
            return;
        }
        if (1.0f <= answer)
            actor_start_idle(actor);
    }
    if (actor_close_in_on_target(actor, target, 1.0f, 0.0f, 0))
        actor_start_idle(actor);
}
