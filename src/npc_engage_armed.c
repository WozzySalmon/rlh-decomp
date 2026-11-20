/* npc_engage_armed 0x134be8: UNCHECKED (match_check.py: NO MATCH, 225 words differ, ours 256 words, original 263;
 * the first vector is reached through other registers where the original uses v0 or copies it to a0, and the
 * floats and stack slots after it move (the pattern of npc_distance_at_least); 2026-11-20: was a forced match, its
 * three register pins dropped by the owner's rule of 2026-11-19). The forced match's notes: the two VU0 distance
 * blocks got their own helpers and stack shapes, the kind-data base and reply-value register were made explicit,
 * and the shared idle-store tail was written out at both call sites.
 * An armed character engaging its target. Drops
 * the target (NPC_STATE_IDLE, or NPC_STATE_FOLLOW when it strayed beyond the follow distance of the
 * actor it follows) when the target is out of range. Stuck against a wall for 3 s it goes idle. Without
 * line of sight it runs to its move target; with it, a type 3 character the target is looking at that is
 * within 4 starts clip 0x8d (NPC_STATE_MELEE); otherwise it closes in, and in reach asks the target
 * (message 0x49) whether to shoot (NPC_STATE_SHOOT with a shot row) or looks for a target. */
#include "npc.h"
#include "cone.h"
#include "path.h"

/* The VU0 distance with the two operands copied into local points first. The followed-actor check needs this
 * extra copy level; the melee check below copies its points straight into the aligned array. */
static __inline__ float follow_distance(RwV3d *from, RwV3d *to)
{
    RwV3d p, q;
    float v[8] __attribute__((aligned(16)));
    float *pa;
    float r;

    p.x = from->x; p.y = from->y; p.z = from->z;
    q.x = to->x; q.y = to->y; q.z = to->z;
    pa = v;
    pa[0] = p.x; pa[1] = p.y; pa[2] = p.z;
    pa[4] = q.x; pa[5] = q.y; pa[6] = q.z;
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

/* The VU0 distance straight from the two copied points, as the melee check does. */
static __inline__ float melee_distance(RwV3d *p, RwV3d *q)
{
    float v[8] __attribute__((aligned(16)));
    float *pa;
    float r;

    pa = v;
    pa[0] = p->x; pa[1] = p->y; pa[2] = p->z;
    pa[4] = q->x; pa[5] = q->y; pa[6] = q->z;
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

void npc_engage_armed(Actor *actor)
{
    Npc *npc = (Npc *)actor;
    char *d = ACTOR_DATA(actor);
    Actor *target = npc->target;
    RwV3d first, second;
    float a, b, c, d2;
    float near_range;
    int reply;
    int answer;
    Actor *saved;
    unsigned int flags2;
    int raw_range;

    if (!npc_target_in_range(actor, target)) {
        npc->state = NPC_STATE_IDLE;
        *(int *)(d + 36) = -1;
        npc->target = 0;
        return;
    }
    if (*(Actor **)(d + 184)) {
        {
            RwV3d *p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
            first.x = p->x; first.y = p->y; first.z = p->z;
        }
        {
            Actor *follow = *(Actor **)(d + 184);
            RwV3d *p = follow->attach ? actor_target_position(follow->attach) : &follow->pos;
            second.x = p->x; second.y = p->y; second.z = p->z;
        }
        {
            float dist = follow_distance(&first, &second);
            get_follow_distance(&a, &b, &c, &d2);
            if (c < dist) {
                npc->state = NPC_STATE_FOLLOW;
                *(int *)(d + 36) = -1;
                npc->target = 0;
                return;
            }
        }
    }
    flags2 = actor->flags2;
    if (flags2 & 0x100000) {
        *(float *)(d + 200) += FRAME_TIME;
        if (3.0f < *(float *)(d + 200)) {
            actor_start_idle(actor);
            *(float *)(d + 200) = 0.0f;
            npc->state = NPC_STATE_IDLE;
            return;
        }
    } else if (!(flags2 & 0x20000) && 0.0f < *(float *)(d + 200)) {
        *(float *)(d + 200) -= FRAME_TIME;
    }
    if (!line_of_sight(actor, target, 0, 0))
        goto lose_sight;
    raw_range = *(int *)(d + 44);
    npc->field_290 = 0;
    near_range = (float)(unsigned int)raw_range;
    if (actor->type == 3 && ((Npc *)target)->target == actor) {
        {
            RwV3d *p = target->attach ? actor_target_position(target->attach) : &target->pos;
            first.x = p->x; first.y = p->y; first.z = p->z;
        }
        {
            RwV3d *p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
            second.x = p->x; second.y = p->y; second.z = p->z;
        }
        if (melee_distance(&first, &second) < 4.0f) {
            actor_start_clip(actor, 0x8d, 0x12);
            npc->state = NPC_STATE_MELEE;
            return;
        }
    }
    if (!actor_close_in_on_target(actor, target, near_range, 0.0f, 2))
        return;
    actor_send_message(target, actor, 0x49, (int)&reply, 0);
    answer = reply;
    if (answer) {
        *(NpcShootRow **)(d + 92) = (NpcShootRow *)npc_type_clip_entry(actor->type, npc_armed_clip_table, actor->anim->group, 0);
        npc->state = NPC_STATE_SHOOT;
        return;
    }
    saved = npc->target;
    if (!npc_look_for_target(actor, 1))
        npc->target = saved;
    return;
lose_sight:
    if (!path_step_run(actor, (PathNode *)&npc->move_target, actor->bounding_radius))
        return;
    npc->state = NPC_STATE_IDLE;
    return;
}
