/* npc_engage_armed 0x134be8: byte for byte the original's (match_check.py: MATCH, 2026-11-21, since both VU0
 * distances are written out where they are used, the follow check's points copied into one aligned float[8] and
 * the distance taken on a second).
 * An armed character engaging its target. Drops
 * the target (NPC_STATE_IDLE, or NPC_STATE_FOLLOW when it strayed beyond the follow distance of the
 * actor it follows) when the target is out of range. Stuck against a wall for 3 s it goes idle. Without
 * line of sight it runs to its move target; with it, a type 3 character the target is looking at that is
 * within 4 starts clip 0x8d (NPC_STATE_MELEE); otherwise it closes in, and in reach asks the target
 * (message 0x49) whether to shoot (NPC_STATE_SHOOT with a shot row) or looks for a target. */
#include "npc.h"
#include "cone.h"
#include "path.h"

/* The two points of the follow check copied into the first half and second half of `t` (16 bytes apart, the
 * fourth word of each not written), then the VU0 distance between those copies on `u` (maths.h's VU0_DISTANCE_T8);
 * the melee check's distance is on `t` itself (verified: the original's slots at sp+32 and sp+64). */
#define T_POINT(n) ((RwV3d *)(t + 4 * (n)))

void npc_engage_armed(Actor *actor)
{
    Npc *npc = (Npc *)actor;
    char *d = ACTOR_DATA(actor);
    Actor *target = npc->target;
    RwV3d first, second;
    float t[8] __attribute__((aligned(16)));
    float u[8] __attribute__((aligned(16)));
    float a, b, c, d2;
    float md;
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
            float dist;

            T_POINT(0)->x = first.x; T_POINT(0)->y = first.y; T_POINT(0)->z = first.z;
            T_POINT(1)->x = second.x; T_POINT(1)->y = second.y; T_POINT(1)->z = second.z;
            VU0_DISTANCE_T8(dist, u, *T_POINT(0), *T_POINT(1));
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
    npc->route_node = 0;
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
        VU0_DISTANCE_T8(md, t, first, second);
        if (md < 4.0f) {
            actor_start_clip(actor, 0x8d, 0x12);
            npc->state = NPC_STATE_MELEE;
            return;
        }
    }
    if (!actor_close_in_on_target(actor, target, near_range, 2, 0.0f))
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
