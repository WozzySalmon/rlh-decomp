/* npc_update 0x135958: a character's update. Takes a pending item, wakes a
 * kind-0x14 one, gives control back if the controlled actor's own player
 * is down, then, when its update trigger is set, runs the state's step.
 * The original is one function (frame 0x100) whose switch cases the export
 * split into the "functions" npc_state_idle 0x135ac4 (NPC_STATE_IDLE),
 * npc_state_oneshot 0x135d8c (NPC_STATE_ONE_SHOT), npc_advance_script_list
 * 0x136320 (NPC_STATE_SCRIPT), npc_wait_step 0x1363ec (NPC_STATE_WAIT) and
 * npc_state_talk 0x1364c4 (NPC_STATE_TALK);
 * they are jumped to, not called, so they are written here as the cases'
 * bodies, in one frame of the same size (their callees read stack that
 * the nested wait loops leave: a frame of another size changed the sound
 * listener's matrix). Cases the export names nowhere are written here too
 * (verified from the disassembly, jump table 0x3f64a0). */
#include "npc.h"
#include "actor_kind.h"
#include "trigger.h"
#include "screen.h"
#include "collision.h"
#include "rand.h"

static __inline__ void notify_end(Npc *npc, Actor *actor, int data)
{
    if (npc->notify != 0)
        actor_send_message(npc->notify, actor, MSG_START, data, 0);
    npc->state_return = NPC_STATE_IDLE;
    npc->state = NPC_STATE_ONE_SHOT;
}

/* States 6 and 9: play `clip`, tell the notify actor at frame 0x14. */
static __inline__ void notified_clip(Npc *npc, Actor *actor, int clip)
{
    if (actor->anim->clip != clip)
        actor_start_clip(actor, clip, 0x12);
    if (actor_clip_frame(actor) != 0x14)
        return;
    notify_end(npc, actor, 0);
}

/* The state ends when a step function reports it is done. */
#define finish_if(actor, done) do { if (done) npc_set_state((actor), NPC_STATE_IDLE); } while (0)

static __inline__ RwV3d *target_position(Actor *target)
{
    return target->attach ? actor_target_position(target->attach) : &target->pos;
}

void npc_update(Actor *actor)
{
    Npc *npc = (Npc *)actor;
    NpcStats *stats;
    int state;

    if (npc->pending_item != -1)
        npc_take_pending_item(actor);
    if ((actor->flags & 2) && npc->kind == 0x14) {
        *(int *)((char *)actor + 0x110) = 1;   /* open */
        actor->flags2 |= 0x800000;
    }
    if (actor == controlled_actor) {
        Npc *player = (Npc *)actor_of_kind_type(KIND_PLAYER, 1);

        if (player->health <= 0)
            actor_give_control(actor, 0);
    }
    if (!trigger_get(npc->update_trigger))
        return;
    if (npc->hold_idle != 0 && npc->state == NPC_STATE_IDLE)
        npc->state = NPC_STATE_FOLLOW;
    state = npc->state;
    if ((unsigned int)state >= NPC_STATE_COUNT)
        return;
    stats = npc->stats;

    switch (state) {
    case NPC_STATE_WEAPON_POSE:
        if (actor_clip_done(actor))
            npc->state = npc->script ? NPC_STATE_SCRIPT : NPC_STATE_IDLE;
        break;
    case NPC_STATE_CROUCH:
        npc_state_crouch(actor);
        break;
    case NPC_STATE_KNOCKDOWN:
        if (!actor_clip_done(actor) && !(actor->flags & 8))
            break;
        if (actor == controlled_actor) {
            actor_sound_stop(npc->voice, 0.4f);
            npc->voice = -1;
            actor_give_control(actor, 0);
        }
        if (npc->field_218 == 0) {
            if (actor->flags2 & 0x40) {
                npc->state = NPC_STATE_NONE;
            } else {
                actor->flags &= ~0x1000000;
            }
            break;
        }
        npc->state = NPC_STATE_DOWNED;
        npc->timer = rand_float_range(1.0f, 2.0f);
        npc->route_goal = -1;
        actor_start_clip(actor, 0x6c, 0x12);
        break;
    case NPC_STATE_IDLE:
    idle_state:    /* NPC_STATE_FOLLOW falls into this (verified: 0x135abc sets NPC_STATE_IDLE, then runs 0x135ac4) */
    {
        int clip;

        if (npc->script != 0) {
            npc->state = NPC_STATE_SCRIPT;
            return;
        }
        if (talk_line.handle != 0 && talk_line.active != 0 && talk_line.speaker == actor) {
            clip = npc_talk_clip(actor);
            if (clip == 0)
                return;
            if (clip != 1) {
                actor_start_clip(actor, clip, 0x12);
                return;
            }
            npc_start_clip_unless_playing(actor, 1, 0x11);
            return;
        }
        npc_idle(actor);
    }
        break;
    case NPC_STATE_HIT:
        npc->state_return = NPC_STATE_IDLE;
        npc->state = NPC_STATE_ONE_SHOT;
        break;
    case NPC_STATE_USE_7A:
        notified_clip(npc, actor, 0x7a);
        break;
    case NPC_STATE_USE_7B:
    case NPC_STATE_USE_7B_ALT:
        if (actor->anim->clip != 0x7b)
            actor_start_clip(actor, 0x7b, 0x12);
        if (actor_clip_frame(actor) != 0x28)
            break;
        notify_end(npc, actor, npc->state == NPC_STATE_USE_7B_ALT);
        break;
    case NPC_STATE_USE_7D:
        notified_clip(npc, actor, 0x7d);
        break;
    case NPC_STATE_QUICK_TURN:
        actor_play_and_turn(actor, 0x1b, stats->turn_rate);
        finish_if(actor, actor_clip_done(actor));
        break;
    case NPC_STATE_SCRIPT:
        goto advance_script_list;
    case NPC_STATE_SCRIPT_STEP:
        script_run_actions(actor, npc->script, npc->script_count, npc->script_mask, &npc->script_cursor);
        break;
    case NPC_STATE_TURN_IN_PLACE:
        actor_play_and_turn_in_place(actor, 0x12, stats->turn_rate);
        break;
    case NPC_STATE_TURN_BACK:
        actor_play_and_turn_in_place_reverse(actor, 0x11, stats->turn_rate);
        break;
    case NPC_STATE_TURN_TO_TARGET:
        if (actor_turn_toward_point(actor, target_position(npc->target), 0)) {
            int clip = actor->anim->clip;

            if ((unsigned int)(clip - 0x11) < 2)
                npc_start_clip_unless_playing(actor, 1, 0x11);
            npc_set_state(actor, NPC_STATE_IDLE);
        }
        break;
    case NPC_STATE_ONE_SHOT:
    {
        if (!actor_clip_done(actor)) {
            float frame;

            if (!(actor->anim->mode & 1))
                return;
            frame = (float)actor_clip_frame(actor);
            if (frame != anim_clip_length(actor->anim) * 30.0f)
                return;
        }
        npc_set_state(actor, npc->state_return);
    }
        break;
    case NPC_STATE_WAIT:
    {
        int done = 0;
        float timer;

        if (actor->anim->clip != 0x37 && npc_clip_interruptible(actor))
            npc_start_clip_unless_playing(actor, 1, 0x11);
        if (npc->wait_trigger != 0)
            done = trigger_get(npc->wait_trigger) != 0;
        timer = npc->timer;
        if (timer > 0.0f) {
            timer = timer - FRAME_TIME;
            done = 1;
            npc->timer = timer;
            if (!(timer <= 0.0f))
                done = 0;
        } else if (timer < 0.0f) {
            timer = timer + 1.0f;
            done = 1;
            npc->timer = timer;
            if (!(0.0f <= timer))
                done = 0;
        }
        if (!done)
            return;
        npc_set_state(actor, npc->state_return);
        npc->timer = 0.0f;
        npc->wait_trigger = 0;
    }
        break;
    case NPC_STATE_TALK:
    {
        int clip;

        if (talk_line.active != 0 && talk_line.speaker == actor) {
            clip = npc_talk_clip(actor);
            if (clip != 0) {
                if (clip == 1)
                    npc_start_clip_unless_playing(actor, 1, 0x11);
                else
                    actor_start_clip(actor, clip, 0x12);
            }
        } else if (npc_clip_interruptible(actor)) {
            npc_start_clip_unless_playing(actor, 1, 0x11);
        }
        if (voice_over_is_playing(npc->voice))
            return;
        npc_set_state(actor, npc->state_return);
        npc->wait_trigger = 0;
    }
        break;
    case NPC_STATE_ARM_WEAPON:
        if (npc->weapon != 0) {
            if (actor->anim->clip != 0x3a) {
                if (npc->arm_state == 2)
                    actor_start_clip(actor, 0x3a, 6);
                else
                    actor_start_clip(actor, 0x3a, 2);
            }
            if (actor_clip_frame(actor) == 20) {
                if (npc->arm_state == 2)
                    npc->weapon->flags |= 8;
                else
                    npc->weapon->flags &= ~8;
            }
        }
        if (!actor_clip_done(actor))
            break;
        npc->arm_state = (npc->arm_state == 2) ? 3 : 0;
        npc->state = NPC_STATE_IDLE;
        break;
    case NPC_STATE_ENGAGE:
        if (npc->weapon != 0)
            npc_engage_armed(actor);
        else
            npc_engage_unarmed(actor);
        break;
    case NPC_STATE_SHOOT:
        npc_state_shoot(actor);
        break;
    case NPC_STATE_MELEE:
        npc_state_melee(actor);
        break;
    case NPC_STATE_RELOAD:
        if (npc_state_reload(actor)) {
            actor_start_clip(actor, 0x37, 0x41);
            npc->state = NPC_STATE_ENGAGE;
        }
        break;
    case NPC_STATE_HOLD_POSE: {
        int clip = actor->anim->clip;

        if (clip == 0x26) {
            actor_start_clip(actor, 0x25, 1);
        } else if (clip == 0x25) {
            if (actor_clip_frame(actor) == 1 && rand_int_range(0, 100) >= 0x60) {
                if (anim_clip_lookup(0x26, actor->anim->group)) {
                    actor_start_clip(actor, 0x26, 2);
                    npc->state_return = NPC_STATE_HOLD_POSE;
                    npc->state = NPC_STATE_ONE_SHOT;
                }
            }
        }
        if (npc->script != 0)
            goto advance_script_list;
        break;
    }
    case NPC_STATE_DOWNED:
        if (actor->anim->clip == 0x6c) {
            if (actor_clip_done(actor))
                actor_start_clip(actor, 0x13, 1);
            break;
        }
        if (npc->timer > 0.0f) {
            npc->timer = npc->timer - FRAME_TIME;
            break;
        } else {
            RwV3d here, other;
            ActorQuery query;
            Actor *found;
            int clear = 0;

            here = *target_position(actor);
            actor_send_message(actor, actor, MSG_AIM_POINT, (int)&here, 0);
            actor_query_init_ret(&query, 0, &here, (float)stats->near_range, 360.0f);
            actor_query_set_filter(&query, 4);
            found = actor_query_iterate(&query);
            while (found != 0) {
                actor_send_message(found, actor, MSG_AIM_POINT, (int)&other, 0);
                clear = collision_line_clear(&other, &here);
                found = actor_query_iterate(&query);
                if (clear)
                    break;
            }
            if (!clear) {
                npc->state = NPC_STATE_GET_UP;
                npc->health = stats->start_health;
                npc->timer = rand_float_range(2.0f, 5.0f);
            } else {
                npc->timer = rand_float_range(1.0f, 2.0f);
            }
        }
        break;
    case NPC_STATE_GET_UP:
        if (npc->timer > 0.0f) {
            npc->timer = npc->timer - FRAME_TIME;
            break;
        }
        if (actor->anim->clip == 0x13) {
            body_use_cylinder(actor);
            actor_start_clip(actor, 0x22, 0x12);
        }
        if (actor_clip_done(actor)) {
            actor->flags &= ~0x1000000;
            npc->state = NPC_STATE_IDLE;
        }
        break;
    case NPC_STATE_DEAD:
        if (actor->anim->clip == 0x6c) {
            if (actor_clip_done(actor)) {
                actor_start_clip(actor, 0x13, 0x12);
                npc_dying_step = 0;
            }
        } else if (npc_dying_step == 0) {
            npc_dying_step = 1;
        } else {
            game_over_set(2, 0, -1);
        }
        break;
    case NPC_STATE_BACK_STEP:
        actor_play_and_back_step(actor, 0x2b, stats->walk_speed);
        break;
    case NPC_STATE_STRAFE:
        finish_if(actor, actor_strafe_around(actor, npc->target, 20.0f, 2));
        break;
    case NPC_STATE_FOLLOW:
        if (actor_follow_step(actor, npc->hold_idle)) {
            float reply;

            actor_send_message(actor, 0, MSG_MOVE_SPEED, (int)&reply, 0);
            if (npc->weapon == 0)
                break;
            if (2.0f <= reply)
                break;
            if (!npc_look_for_target(actor, 0))   /* verified: 0x135ab4 leaves when it returns 0 */
                break;
        }
        npc->state = NPC_STATE_IDLE;
        goto idle_state;
    case NPC_STATE_STEP_ASIDE:
        if (npc_distance_at_least(actor, controlled_actor, 3.0f)) {
            npc_set_state(actor, NPC_STATE_IDLE);
            break;
        }
        finish_if(actor, path_step_walk(actor, &npc->move_target, npc->step_radius));
        break;
    case NPC_STATE_ROUTE:
        finish_if(actor, path_follow_step(actor, npc->goal_node));
        break;
    case NPC_STATE_CLOSE_IN:
        finish_if(actor, actor_close_in_on_target(actor, npc->target, 1.0f, 0.0f, 2));
        break;
    case NPC_STATE_WALK:
        if (actor->type == 0xc && npc->voice == -1 && !(actor->flags & 1))
            npc->voice = actor_play_sound(0x113, actor, 0, 0.0f, 0.0f, 0);
        actor_step_walk_clip(actor, 0x29, npc->stats->walk_speed);
        break;
    case NPC_STATE_WALK_TO_POINT:
        finish_if(actor, actor_walk_until_distance(actor, &npc->move_target, npc->step_radius));
        break;
    case NPC_STATE_PATH_WALK:
        finish_if(actor, path_step_walk(actor, &npc->move_target, npc->step_radius));
        break;
    case NPC_STATE_RUN:
        if (actor->type == 0xc && npc->voice == -1 && !(actor->flags & 1))
            npc->voice = actor_play_sound(0x111, actor, 0, 0.0f, 0.0f, 0);
        actor_step_run_clip(actor, 0x2a, npc->stats->run_speed);
        break;
    case NPC_STATE_PATH_RUN:
        finish_if(actor, path_step_run(actor, (PathNode *)&npc->move_target, npc->step_radius));
        break;
    case NPC_STATE_KEEP_AWAY_POINT:
        finish_if(actor, actor_keep_away(actor, &npc->move_target, npc->step_radius));
        break;
    case NPC_STATE_KEEP_AWAY:
        npc_state_keep_away(actor);
        break;
    default:
        break;
    }
    return;

advance_script_list:
    {
        void *script = npc->script;
        Actor *result;
        int state;

        result = (Actor *)script_run_actions(actor, script, npc->script_count, npc->script_mask, &npc->script_cursor);
        state = npc->state;
        if (result != actor && script == npc->script) {
            npc->script = 0;
            if (state == NPC_STATE_SCRIPT) {
                if (npc->route_goal == -1) {
                    npc->state = NPC_STATE_IDLE;
                    state = NPC_STATE_IDLE;
                } else {
                    npc->state = NPC_STATE_ROUTE;
                    if (result != 0) {
                        state = NPC_STATE_ROUTE;
                    } else if (npc->script_mask & 1) {
                        path_node_run_actions(actor, (PathNode *)npc->patrol_target);
                        state = npc->state;
                    }
                }
            }
        }
        if (state == NPC_STATE_SCRIPT_STEP)
            script_run_actions(actor, npc->script, npc->script_count, npc->script_mask, &npc->script_cursor);
    }
}
