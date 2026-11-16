/* npc_update 0x135958: a character's update. Takes a pending item, wakes a
 * kind-0x14 one, gives control back if the controlled actor's own player
 * is down, then, when its update trigger is set, runs the state's step.
 * The original is one function (frame 0x100) whose switch cases the export
 * split into the "functions" npc_state_idle 0x135ac4 (state 4),
 * npc_state_oneshot 0x135d8c (0x12), npc_advance_script_list 0x136320
 * (0xd), npc_wait_step 0x1363ec (0x13) and npc_state_talk 0x1364c4 (0x14);
 * they are jumped to, not called, so they are written here as the cases'
 * bodies, in one frame of the same size (their callees read stack that
 * the nested wait loops leave: a frame of another size changed the sound
 * listener's matrix). Cases the export names nowhere are written here too
 * (verified from the disassembly, jump table 0x3f64a0). */
#include "npc.h"
#include "trigger.h"
#include "screen.h"
#include "collision.h"
#include "rand.h"

static __inline__ void notify_end(Npc *npc, Actor *actor, int data)
{
    if (npc->notify != 0)
        actor_send_message(npc->notify, actor, MSG_START, data, 0);
    npc->state_return = 4;
    npc->state = 0x12;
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
#define finish_if(actor, done) do { if (done) npc_set_state((actor), 4); } while (0)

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
        Npc *player = (Npc *)actor_of_kind_type(5, 1);

        if (player->health <= 0)
            actor_give_control(actor, 0);
    }
    if (!trigger_get(npc->update_trigger))
        return;
    if (npc->hold_idle != 0 && npc->state == 4)
        npc->state = 0x21;
    state = npc->state;
    if ((unsigned int)state >= 0x2e)
        return;
    stats = npc->stats;

    switch (state) {
    case 1:
        if (actor_clip_done(actor))
            npc->state = npc->script ? 0xd : 4;
        break;
    case 2:
        npc_state_crouch(actor);
        break;
    case 3:
        if (!actor_clip_done(actor) && !(actor->flags & 8))
            break;
        if (actor == controlled_actor) {
            actor_sound_stop(npc->voice, 0.4f);
            npc->voice = -1;
            actor_give_control(actor, 0);
        }
        if (npc->field_218 == 0) {
            if (actor->flags2 & 0x40) {
                npc->state = 0;
            } else {
                actor->flags &= ~0x1000000;
            }
            break;
        }
        npc->state = 0x1b;
        npc->timer = rand_float_range(1.0f, 2.0f);
        npc->route_goal = -1;
        actor_start_clip(actor, 0x6c, 0x12);
        break;
    case 4:
    idle_state:    /* case 33 falls into this (verified: 0x135abc sets state 4, then runs 0x135ac4) */
    {
        int clip;

        if (npc->script != 0) {
            npc->state = 0xd;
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
    case 5:
        npc->state_return = 4;
        npc->state = 0x12;
        break;
    case 6:
        notified_clip(npc, actor, 0x7a);
        break;
    case 7:
    case 8:
        if (actor->anim->clip != 0x7b)
            actor_start_clip(actor, 0x7b, 0x12);
        if (actor_clip_frame(actor) != 0x28)
            break;
        notify_end(npc, actor, npc->state == 8);
        break;
    case 9:
        notified_clip(npc, actor, 0x7d);
        break;
    case 11:
        actor_play_and_turn(actor, 0x1b, stats->turn_rate);
        finish_if(actor, actor_clip_done(actor));
        break;
    case 13:
        goto advance_script_list;
    case 14:
        script_run_actions(actor, npc->script, npc->script_count, npc->script_mask, &npc->script_cursor);
        break;
    case 15:
        actor_play_and_turn_in_place(actor, 0x12, stats->turn_rate);
        break;
    case 16:
        actor_play_and_turn_in_place_reverse(actor, 0x11, stats->turn_rate);
        break;
    case 17:
        if (actor_turn_toward_point(actor, target_position(npc->target), 0)) {
            int clip = actor->anim->clip;

            if ((unsigned int)(clip - 0x11) < 2)
                npc_start_clip_unless_playing(actor, 1, 0x11);
            npc_set_state(actor, 4);
        }
        break;
    case 18:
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
    case 19:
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
    case 20:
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
    case 21:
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
        npc->state = 4;
        break;
    case 22:
        if (npc->weapon != 0)
            npc_engage_armed(actor);
        else
            npc_engage_unarmed(actor);
        break;
    case 23:
        npc_state_shoot(actor);
        break;
    case 24:
        npc_state_melee(actor);
        break;
    case 25:
        if (npc_state_reload(actor)) {
            actor_start_clip(actor, 0x37, 0x41);
            npc->state = 0x16;
        }
        break;
    case 26: {
        int clip = actor->anim->clip;

        if (clip == 0x26) {
            actor_start_clip(actor, 0x25, 1);
        } else if (clip == 0x25) {
            if (actor_clip_frame(actor) == 1 && rand_int_range(0, 100) >= 0x60) {
                if (anim_clip_lookup(0x26, actor->anim->group)) {
                    actor_start_clip(actor, 0x26, 2);
                    npc->state_return = 0x1a;
                    npc->state = 0x12;
                }
            }
        }
        if (npc->script != 0)
            goto advance_script_list;
        break;
    }
    case 27:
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
                npc->state = 0x1c;
                npc->health = stats->start_health;
                npc->timer = rand_float_range(2.0f, 5.0f);
            } else {
                npc->timer = rand_float_range(1.0f, 2.0f);
            }
        }
        break;
    case 28:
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
            npc->state = 4;
        }
        break;
    case 29:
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
    case 31:
        actor_play_and_back_step(actor, 0x2b, stats->walk_speed);
        break;
    case 32:
        finish_if(actor, actor_strafe_around(actor, npc->target, 20.0f, 2));
        break;
    case 33:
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
        npc->state = 4;
        goto idle_state;
    case 34:
        if (npc_distance_at_least(actor, controlled_actor, 3.0f)) {
            npc_set_state(actor, 4);
            break;
        }
        finish_if(actor, path_step_walk(actor, &npc->move_target, npc->step_radius));
        break;
    case 35:
        finish_if(actor, path_follow_step(actor, npc->goal_node));
        break;
    case 36:
        finish_if(actor, actor_close_in_on_target(actor, npc->target, 1.0f, 0.0f, 2));
        break;
    case 37:
        if (actor->type == 0xc && npc->voice == -1 && !(actor->flags & 1))
            npc->voice = actor_play_sound(0x113, actor, 0, 0.0f, 0.0f, 0);
        actor_step_walk_clip(actor, 0x29, npc->stats->walk_speed);
        break;
    case 38:
        finish_if(actor, actor_walk_until_distance(actor, &npc->move_target, npc->step_radius));
        break;
    case 39:
        finish_if(actor, path_step_walk(actor, &npc->move_target, npc->step_radius));
        break;
    case 42:
        if (actor->type == 0xc && npc->voice == -1 && !(actor->flags & 1))
            npc->voice = actor_play_sound(0x111, actor, 0, 0.0f, 0.0f, 0);
        actor_step_run_clip(actor, 0x2a, npc->stats->run_speed);
        break;
    case 43:
        finish_if(actor, path_step_run(actor, (PathNode *)&npc->move_target, npc->step_radius));
        break;
    case 44:
        finish_if(actor, actor_keep_away(actor, &npc->move_target, npc->step_radius));
        break;
    case 45:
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
            if (state == 0xd) {
                if (npc->route_goal == -1) {
                    npc->state = 4;
                    state = 4;
                } else {
                    npc->state = 0x23;
                    if (result != 0) {
                        state = 0x23;
                    } else if (npc->script_mask & 1) {
                        path_node_run_actions(actor, (PathNode *)npc->patrol_target);
                        state = npc->state;
                    }
                }
            }
        }
        if (state == 0xe)
            script_run_actions(actor, npc->script, npc->script_count, npc->script_mask, &npc->script_cursor);
    }
}
