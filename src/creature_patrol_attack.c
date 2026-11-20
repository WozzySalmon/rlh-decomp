/* creature_patrol_attack 0x11b9c8: update of a patrolling creature that has seen the player (the target is the
 * controlled actor). Counts its two timers (+0x250, +0x260) down; outside phases 0, 5 and 6, closer than 5
 * units it attacks at once. By boss_phase (verified from the disassembly, roles inferred): 0 pick the path
 * node field_18c and route to it, 5 follow the route, 6 walk to the node, 7 choose the next node from the
 * graph, 1 wait for a clear line (or turn to the player), 9 run the node's arrival actions, 2 walk to the
 * move target turning and choosing the walk clip by the direction, 4 shoot with the event frame, 8 turn and
 * pick an attack, 3 play the attack and fire on its two frames. Phase 7 / 2 / 4 end by a random 2 to 5 s timer.
 * 2026-11-20: its empty asm (it clobbered the saved registers, to give the original's frame) and the frame pad
 * local only that asm used were dropped by the owner's rule of 2026-11-19; the end label now ends with a return,
 * since cc1 crashed on the bare label; match_check.py: NO MATCH, 816 words differ (815 with the asm);
 * swap_check.py SAME without it.
 */
#include "creature_update.h"
#include "collision.h"
#include "path.h"
#include "script.h"
#include "rand.h"
#include "maths.h"
#include "camera_actor.h"
#include "system.h"

typedef struct Pos4 {
    RwV3d v;
    float pad;                   /* the message may write a fourth word */
} Pos4;

#define TICK 0.033333335f

void creature_patrol_attack(Creature *creature)
{
    Actor *self = (Actor *)creature;
    Pos4 me, tgt;
    PathNode *node;
    RwV3d fwd, *p;
    float dist, side, fore;
    int cur, want;
    float timer;

    actor_send_message(self, self, MSG_AIM_POINT, (int)&me, 0);
    actor_send_message(controlled_actor, self, MSG_AIM_POINT, (int)&tgt, 0);
    ACTOR_FIELD(creature, float, 0x260) = ACTOR_FIELD(creature, float, 0x260) - TICK;
    ACTOR_FIELD(creature, float, 0x250) = ACTOR_FIELD(creature, float, 0x250) - TICK;
    if (creature->boss_phase != 0 && creature->boss_phase != 5 && creature->boss_phase != 6) {
        if (vu0_distance(&me.v, &tgt.v) < 5.0f) {
            creature_attack_target(creature, controlled_actor);
            goto done;
        }
    }
    switch (creature->boss_phase) {
    case 0:
        if (creature->field_18c >= 0 && (node = path_node_by_index(creature->field_18c)) != 0) {
            int phase;

            creature->route_goal = (RwV3d *)node;
            creature->move_target.x = node->pos.x;
            creature->move_target.y = node->pos.y;
            creature->move_target.z = node->pos.z;
            creature->move_target.y = me.v.y;
            if (collision_line_clear(&me.v, &creature->move_target))
                phase = 6;
            else if (actor_follow_route_to_point(self, &creature->move_target))
                phase = 5;
            else
                goto lost;
            creature->boss_phase = phase;
            creature->target = controlled_actor;
            goto done;
        }
        goto lost;
    case 5:
        if (!actor_follow_route_to_point(self, &creature->move_target))
            creature->boss_phase = 6;
        break;
    case 6:
        if (actor_turn_toward_point(self, &creature->move_target, 0)
            && path_step_run(self, (PathNode *)&creature->move_target, 1.0f)) {
            ACTOR_FIELD(creature, float, 0x250) = rand_float_range(2.0f, 5.0f);
            ACTOR_FIELD(creature, float, 0x260) = rand_float_range(2.0f, 5.0f);
            creature->boss_phase = 7;
            creature->route_prev = 0;
        }
        break;
    case 7: {
        PathNode *prev = (PathNode *)creature->route_prev;

        creature->route_prev = creature->route_goal;
        node = path_choose_successor(self, (PathNode *)creature->route_goal, prev, creature->route_flags, 0.0f);
        if (node) {
            creature->boss_phase = 1;
            creature->move_target.x = node->pos.x;
            creature->route_node = node;
            creature->move_target.y = node->pos.y;
            creature->route_goal = (RwV3d *)node;
            creature->move_target.z = node->pos.z;
            creature->move_target.y = me.v.y;
            goto done;
        }
        goto lost;
    }
    case 1:
        if (collision_line_clear(&me.v, &tgt.v)) {
            timer = ACTOR_FIELD(creature, float, 0x260);
            if (timer < 1.0f) {
                if (timer <= 0.0f)
                    creature->boss_phase = 8;
                else
                    ACTOR_FIELD(creature, float, 0x250) = timer + TICK;
                break;
            }
            creature->boss_phase = 9;
        } else {
            timer = ACTOR_FIELD(creature, float, 0x250);
            if (timer <= 0.0f) {
                creature->boss_phase = 9;
                break;
            }
            if (actor_turn_toward_point(self, &tgt.v, 0))
                actor_start_idle(self);
        }
        break;
    case 9:
        node = (PathNode *)creature->route_goal;
        script_run_actions(self, node->actions, node->action_count, 8, 0);
        creature->boss_phase = 2;
        /* fall into phase 2 */
    case 2:
        dist = vu0_distance(&me.v, &creature->move_target);
        if (dist < 1.0f) {
            creature->boss_phase = 7;
            node = (PathNode *)creature->route_goal;
            script_run_actions(self, node->actions, node->action_count, 1, 0);
            goto done;
        }
        if (ACTOR_FIELD(creature, float, 0x260) <= 0.0f && collision_line_clear(&me.v, &tgt.v)
            && (unsigned int)(creature->anim->clip - 200) < 2 && 0.8f < dist) {
            creature->boss_phase = 4;
            goto done;
        }
        actor_turn_at_rate(self, &tgt.v, 0, creature->armor->field_10);
        fwd.x = creature->move_target.x - me.v.x;
        fwd.y = creature->move_target.y - me.v.y;
        fwd.z = creature->move_target.z - me.v.z;
        camera_vu0_normalize(&fwd);
        /* side: the direction's component on the negated back axis; fore: on the forward axis (verified) */
        p = creature->attach ? (RwV3d *)path_point_position(creature->attach) : &creature->back_axis;
        side = (-p->x * fwd.x + -p->y * fwd.y) + -p->z * fwd.z;
        p = creature->attach ? (RwV3d *)((char *)path_point_position(creature->attach) + 0x20) : &self->forward;
        fore = (p->x * fwd.x + p->y * fwd.y) + p->z * fwd.z;
        cur = creature->anim->clip;
        if (0.707f < side)
            want = 200;
        else if (side < -0.707f)
            want = 201;
        else
            want = 0.0f < fore ? 41 : 43;
        self->velocity = fwd;
        creature->flags2 |= 0x400000;
        if (cur == want)
            goto done;
        if (cur - 200U < 2 || cur == 41 || cur == 43) {
            if (dpcmp(fptodp(side), 0.766) <= 0) {
                if (dpcmp(fptodp(side), 0.643) < 0 && dpcmp(fptodp(side), -0.643) > 0)
                    goto start_walk;
                if (dpcmp(fptodp(side), -0.766) >= 0)
                    goto done;
            }
        }
    start_walk:
        actor_start_clip(self, want, 0x11);
        goto done;
    case 4:
        actor_turn_toward_point(self, &tgt.v, 0);
        cur = creature->anim->clip;
        if (cur == 201)
            actor_start_clip(self, 203, 0x12);
        else if (cur == 200)
            actor_start_clip(self, 202, 0x12);
        if (actor_clip_on_event_frame(self)) {
            creature_fire(creature, 1, 1);
            goto done;
        }
        if (actor_clip_done(self)) {
            creature->boss_phase = 2;
            goto retimer;
        }
        break;
    case 8:
        if (actor_turn_toward_point(self, &tgt.v, 0)) {
            AttackRecord *rec = creature_attack_by_index(creature->type, creature_gun_alt_attacks, creature->anim->group, 0);

            creature->attack_cache = (int)rec;
            actor_start_clip(self, rec->clip, 0x12);
            creature->boss_phase = 3;
        }
        break;
    case 3: {
        unsigned int frame = actor_clip_frame(self);
        unsigned int w = *(unsigned int *)((char *)creature->attack_cache + 4);
        unsigned int fa = w & 0xff, fb = (w >> 8) & 0xff;

        if (frame == fa || frame == fb) {
            creature_fire(creature, frame == fa, frame == fb);
            goto done;
        }
        if (actor_clip_done(self)) {
            creature->boss_phase = 7;
            goto retimer;
        }
        actor_turn_toward_point(self, &tgt.v, 0);
        break;
    }
    default:
        break;
    }
    goto done;
retimer:
    ACTOR_FIELD(creature, float, 0x260) = rand_float_range(2.0f, 5.0f);
    goto done;
lost:
    creature->state = CREATURE_STATE_IDLE;
done:
    return;
}
