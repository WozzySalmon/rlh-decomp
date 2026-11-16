/* npc_engage_armed 0x134be8: an armed character engaging its target. Drops
 * the target (NPC_STATE_IDLE, or NPC_STATE_FOLLOW when it strayed beyond the follow distance of the
 * actor it follows) when the target is out of range. Stuck against a wall for 3 s it goes idle. Without
 * line of sight it runs to its move target; with it, a type 3 character the target is looking at that is
 * within 4 starts clip 0x8d (NPC_STATE_MELEE); otherwise it closes in, and in reach asks the target
 * (message 0x49) whether to shoot (NPC_STATE_SHOOT with a shot row) or looks for a target. */
#include "npc.h"
#include "cone.h"
#include "path.h"

static float vu0_distance_between(Actor *a, Actor *b)
{
    RwV3d *pa = a->attach ? actor_target_position(a->attach) : &a->pos;
    RwV3d first = *pa;
    RwV3d *pb = b->attach ? actor_target_position(b->attach) : &b->pos;
    RwV3d second = *pb;

    return vu0_distance(&first, &second);
}

void npc_engage_armed(Actor *actor)
{
    Npc *npc = (Npc *)actor;
    Actor *target = npc->target;
    float near_range;
    int reply = 0;
    Actor *saved;
    unsigned int flags2;
    int next_state;

    if (!npc_target_in_range(actor, target)) {
        next_state = NPC_STATE_IDLE;
        goto drop;
    }
    if (npc->hold_idle) {
        float a, b, c, d;
        float dist = vu0_distance_between(actor, (Actor *)npc->hold_idle);

        get_follow_distance(&a, &b, &c, &d);
        if (c < dist) {
            next_state = NPC_STATE_FOLLOW;
            goto drop;
        }
    }
    flags2 = actor->flags2;
    if (flags2 & 0x100000) {
        npc->stuck_timer += FRAME_TIME;
        if (3.0f < npc->stuck_timer) {
            actor_start_idle(actor);
            npc->stuck_timer = 0.0f;
            npc->state = NPC_STATE_IDLE;
            return;
        }
    } else if (!(flags2 & 0x20000) && 0.0f < npc->stuck_timer) {
        npc->stuck_timer -= FRAME_TIME;
    }
    if (!line_of_sight(actor, target, 0, 0)) {
        if (path_step_run(actor, (PathNode *)&npc->move_target, actor->bounding_radius))
            npc->state = NPC_STATE_IDLE;
        return;
    }
    npc->field_290 = 0;
    near_range = (float)(unsigned int)npc->field_194;
    if (actor->type == 3 && ((Npc *)target)->target == actor) {
        if (vu0_distance_between(target, actor) < 4.0f) {
            actor_start_clip(actor, 0x8d, 0x12);
            npc->state = NPC_STATE_MELEE;
            return;
        }
    }
    if (!actor_close_in_on_target(actor, target, near_range, 0.0f, 2))
        return;
    actor_send_message(target, actor, 0x49, (int)&reply, 0);
    if (reply) {
        npc->shoot_row = (NpcShootRow *)npc_type_clip_entry(actor->type, npc_armed_clip_table, actor->anim->group, 0);
        npc->state = NPC_STATE_SHOOT;
        return;
    }
    saved = npc->target;
    if (!npc_look_for_target(actor, 1))
        npc->target = saved;
    return;
drop:
    npc->state = next_state;
    npc->route_goal = -1;
    npc->target = 0;
}
