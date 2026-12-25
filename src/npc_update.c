/* npc_update 0x135958: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since its cases stand in the
 * original's order, some falling into the next as the original's do, and the character's data block is read through
 * its own base).
 * A character's update. Takes a pending item, wakes a kind-0x14 one, gives control back if the controlled actor's
 * own player is down, then, when its update trigger is set, runs the state's step. The original is one function
 * (frame 0x100) whose switch cases the export split into the "functions" npc_state_idle 0x135ac4 (NPC_STATE_IDLE),
 * npc_state_oneshot 0x135d8c (NPC_STATE_ONE_SHOT), npc_advance_script_list 0x136320 (NPC_STATE_SCRIPT),
 * npc_wait_step 0x1363ec (NPC_STATE_WAIT) and npc_state_talk 0x1364c4 (NPC_STATE_TALK); they are jumped to, not
 * called, so they are written here as the cases' bodies, in one frame of the same size (their callees read stack
 * that the nested wait loops leave: a frame of another size changed the sound listener's matrix). Cases the export
 * names nowhere are written here too (verified from the disassembly, jump table 0x3f64a0). */
#include "npc.h"
#include "actor_kind.h"
#include "trigger.h"
#include "screen.h"
#include "collision.h"
#include "rand.h"

/* A vector as the original keeps one: 16 bytes, the last word unused (inferred: the frame's slots, the actor's fields). */
typedef struct { RwV3d v; float unused; } __attribute__((aligned(16))) PaddedVec;

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

/* The character's data block at actor +0x168, only the words this function reads (npc.h's Npc has the same fields). */
typedef struct NpcData {
    int model;                   /* +0x00 the model group (verified: npc_init) */
    int world_section;           /* +0x04 the world section (verified: actor_create) */
    unsigned int draw_flags;     /* +0x08 KIND_DATA_ bits (verified: actor_draw) */
    int kind;                    /* +0x0c (+0x174) */
    Actor *spawner;              /* +0x10 the spawn that made it (verified: spawn_copy) */
    int spawn_health;            /* +0x14 hit points at spawn (verified: npc_init_stats) */
    int max_health;              /* +0x18 full health (verified: npc_init_stats) */
    int armor_value;             /* +0x1c damage taken off each hit (verified: npc_init_stats) */
    float sight;                 /* +0x20 the view cone in degrees (verified: npc_init_stats) */
    int route_goal;              /* +0x24 (+0x18c) */
    int pending_item;            /* +0x28 (+0x190) */
    int near_range;              /* +0x2c Npc.near_range (verified) */
    int far_range;               /* +0x30 Npc.far_range (verified) */
    unsigned int hit_colour;     /* +0x34 Npc.hit_colour (verified: npc_message) */
    int shadow;                  /* +0x38 shadow mode (verified: shadow_register) */
    float body_mass;             /* +0x3c answered to message 0x74 (verified: npc_message) */
    char unknown_40[0x0c];       /* +0x40 nothing reads it for a character */
    void *script;                /* +0x4c (+0x1b4) */
    int script_count;            /* +0x50 (+0x1b8) */
    int script_cursor;           /* +0x54 (+0x1bc) */
    unsigned int script_mask;    /* +0x58 (+0x1c0) */
    struct NpcShootRow *shoot_row;   /* +0x5c Npc.shoot_row (verified) */
    float fade_in;               /* +0x60 0..1, how faded in it is (verified: actor_tick_timers) */
    float cooldown;              /* +0x64 falls to 0 (verified: actor_tick_timers) */
    float step_radius;           /* +0x68 (+0x1d0) */
    int held_type;               /* +0x6c Npc.held_type (verified) */
    Actor *watched;              /* +0x70 the actor it watches, Npc.watched (verified: npc_message MSG_LOOK_AT) */
    Actor *weapon;               /* +0x74 (+0x1dc) */
    Actor *forward_to;           /* +0x78 Npc.forward_to (verified) */
    Actor *notify;               /* +0x7c (+0x1e4) */
    float timer;                 /* +0x80 (+0x1e8) */
    int wait_trigger;            /* +0x84 (+0x1ec) */
    int wait_flags;              /* +0x88 Npc.wait_arg (verified) */
    int path_walk;               /* +0x8c (+0x1f4) nonzero: it walks its route, 0: it runs; set by message 0x3a
                                  * (verified: path_follow_step) */
    int last_hit_type;           /* +0x90 Npc.last_damage_type (verified) */
    Actor *best_light;           /* +0x94 the nearest light (verified: actor_select_lights) */
    Actor *second_light;         /* +0x98 the next one (verified) */
    int unknown_9c;              /* +0x9c nothing reads it for a character */
    int update_trigger;          /* +0xa0 (+0x208) */
    int lines[3];                /* +0xa4 Npc.voice_line_0..2 (verified: npc_message) */
    int recovers;                /* +0xb0 (+0x218) nonzero: knocked down it lies, then gets up again (verified:
                                  * npc_update) */
    int arm_state;               /* +0xb4 (+0x21c) */
    int leader;                  /* +0xb8 (+0x220) the actor it follows when idle, 0 none (an Actor pointer) (verified:
                                  * npc_update) */
    char unknown_bc[0x04];       /* +0xbc nothing reads it for a character (verified: no use) */
    int voice;                   /* +0xc0 (+0x228) */
} NpcData;

#define POSITION(a) ((a)->attach ? actor_target_position((a)->attach) : &(a)->pos)

static __inline__ int actor_not_hidden(Actor *a)
{
    return !(a->flags & 1);
}

void npc_update(Actor *actor)
{
    Npc *npc = (Npc *)actor;
    NpcData *data = (NpcData *)ACTOR_DATA(actor);

    if (data->pending_item != -1)
        npc_take_pending_item(actor);
    if ((actor->flags & 2) && data->kind == 0x14) {
        actor->body_shape = 1;
        actor->flags2 |= 0x800000;
    }
    if (actor == controlled_actor && ((Npc *)actor_of_kind_type(KIND_PLAYER, 1))->health <= 0)
        actor_give_control(actor, 0);
    if (!trigger_get(data->update_trigger))
        return;
    if (data->leader && npc->state == NPC_STATE_IDLE)
        npc->state = NPC_STATE_FOLLOW;
    switch (npc->state) {
    case NPC_STATE_NONE:
        break;
    case NPC_STATE_FOLLOW:
        if (actor_follow_step(actor, data->leader)) {
            float reply;

            actor_send_message(actor, 0, MSG_MOVE_SPEED, (int)&reply, 0);
            if (!data->weapon || 2.0f <= reply || !npc_look_for_target(actor, 0))
                break;
        }
        npc->state = NPC_STATE_IDLE;
        /* fall into NPC_STATE_IDLE */
    case NPC_STATE_IDLE:
        if (data->script) {
            npc->state = NPC_STATE_SCRIPT;
        } else if (talk_line.levels && talk_line.active && actor == talk_line.speaker) {
            int clip = npc_talk_clip(actor);

            if (clip) {
                if (clip == 1)
                    npc_start_clip_unless_playing(actor, 1, 0x11);
                else
                    actor_start_clip(actor, clip, 0x12);
            }
        } else {
            npc_idle(actor);
        }
        break;
    case NPC_STATE_WALK:
        if (actor->type == 0xc && data->voice == -1 && actor_not_hidden(actor))
            data->voice = actor_play_sound(0x113, actor, 0, 0.0f, 0.0f, 0);
        actor_step_walk_clip(actor, npc->stats->walk_speed, 0x29);
        break;
    case NPC_STATE_RUN:
        if (actor->type == 0xc && data->voice == -1 && actor_not_hidden(actor))
            data->voice = actor_play_sound(0x111, actor, 0, 0.0f, 0.0f, 0);
        actor_step_run_clip(actor, npc->stats->run_speed, 0x2a);
        break;
    case NPC_STATE_TURN_IN_PLACE:
        actor_play_and_turn_in_place(actor, npc->stats->turn_rate, 0x12);
        break;
    case NPC_STATE_TURN_BACK:
        actor_play_and_turn_in_place_reverse(actor, npc->stats->turn_rate, 0x11);
        break;
    case NPC_STATE_TURN_TO_TARGET:
        if (actor_turn_toward_point(actor, POSITION(npc->target), 0)) {
            if ((unsigned int)(actor->anim->clip - 0x11) < 2)
                npc_start_clip_unless_playing(actor, 1, 0x11);
            npc_set_state(actor, NPC_STATE_IDLE);
        }
        break;
    case NPC_STATE_BACK_STEP:
        actor_play_and_back_step(actor, npc->stats->walk_speed, 0x2b);
        break;
    case NPC_STATE_STEP_ASIDE:
        if (npc_distance_at_least(actor, controlled_actor, 3.0f)) {
            npc_set_state(actor, NPC_STATE_IDLE);
            break;
        }
        /* fall into NPC_STATE_PATH_WALK */
    case NPC_STATE_PATH_WALK:
        if (path_step_walk(actor, &npc->move_target, data->step_radius))
            npc_set_state(actor, NPC_STATE_IDLE);
        break;
    case NPC_STATE_WALK_TO_POINT:
        if (actor_walk_until_distance(actor, &npc->move_target, data->step_radius))
            npc_set_state(actor, NPC_STATE_IDLE);
        break;
    case NPC_STATE_PATH_RUN:
        if (path_step_run(actor, (PathNode *)&npc->move_target, data->step_radius))
            npc_set_state(actor, NPC_STATE_IDLE);
        break;
    case NPC_STATE_KEEP_AWAY_POINT:
        if (actor_keep_away(actor, &npc->move_target, data->step_radius))
            npc_set_state(actor, NPC_STATE_IDLE);
        break;
    case NPC_STATE_CLOSE_IN:
        if (actor_close_in_on_target(actor, npc->target, 1.0f, 2, 0.0f))
            npc_set_state(actor, NPC_STATE_IDLE);
        break;
    case NPC_STATE_STRAFE:
        if (actor_strafe_around(actor, npc->target, 20.0f, 2))
            npc_set_state(actor, NPC_STATE_IDLE);
        break;
    case NPC_STATE_ONE_SHOT:
        if (actor_clip_done(actor)
            || ((actor->anim->mode & 1) && (float)actor_clip_frame(actor) == anim_clip_length(actor->anim) * 30.0f))
            npc_set_state(actor, npc->state_return);
        break;
    case NPC_STATE_ROUTE:
        if (path_follow_step(actor, data->path_walk))
            npc_set_state(actor, NPC_STATE_IDLE);
        break;
    case NPC_STATE_QUICK_TURN:
        actor_play_and_turn(actor, npc->stats->turn_rate, 0x1b);
        if (actor_clip_done(actor))
            npc_set_state(actor, NPC_STATE_IDLE);
        break;
    case NPC_STATE_USE_7A:
        if (actor->anim->clip != 0x7a)
            actor_start_clip(actor, 0x7a, 0x12);
        if (actor_clip_frame(actor) == 0x14) {
            if (data->notify)
                actor_send_message(data->notify, actor, MSG_START, 0, 0);
            npc->state = NPC_STATE_ONE_SHOT;
            npc->state_return = NPC_STATE_IDLE;
        }
        break;
    case NPC_STATE_USE_7B:
    case NPC_STATE_USE_7B_ALT:
        if (actor->anim->clip != 0x7b)
            actor_start_clip(actor, 0x7b, 0x12);
        if (actor_clip_frame(actor) == 0x28) {
            if (data->notify)
                actor_send_message(data->notify, actor, MSG_START, npc->state == NPC_STATE_USE_7B_ALT, 0);
            npc->state = NPC_STATE_ONE_SHOT;
            npc->state_return = NPC_STATE_IDLE;
        }
        break;
    case NPC_STATE_USE_7D:
        if (actor->anim->clip != 0x7d)
            actor_start_clip(actor, 0x7d, 0x12);
        if (actor_clip_frame(actor) == 0x14) {
            if (data->notify)
                actor_send_message(data->notify, actor, MSG_START, 0, 0);
            npc->state = NPC_STATE_ONE_SHOT;
            npc->state_return = NPC_STATE_IDLE;
        }
        break;
    case NPC_STATE_HIT:
        npc->state = NPC_STATE_ONE_SHOT;
        npc->state_return = NPC_STATE_IDLE;
        break;
    case NPC_STATE_KNOCKDOWN:
        if (actor_clip_done(actor) || (actor->flags & 8)) {
            if (actor == controlled_actor) {
                actor_sound_stop(data->voice, 0.4f);
                data->voice = -1;
                actor_give_control(actor, 0);
            }
            if (!data->recovers) {
                if (!(actor->flags2 & 0x40))
                    actor->flags &= 0xfeffffff;
                else
                    npc->state = NPC_STATE_NONE;
            } else {
                npc->state = NPC_STATE_DOWNED;
                data->timer = rand_float_range(1.0f, 2.0f);
                data->route_goal = -1;
                actor_start_clip(actor, 0x6c, 0x12);
            }
        }
        break;
    case NPC_STATE_DOWNED:
        if (actor->anim->clip == 0x6c) {
            if (actor_clip_done(actor))
                actor_start_clip(actor, 0x13, 1);
        } else if (0.0f < data->timer) {
            data->timer -= FRAME_TIME;
        } else {
            PaddedVec here;
            PaddedVec other;
            ActorQuery query;
            Actor *found;
            int clear;

            copy_vec3(&here.v, POSITION(actor));
            actor_send_message(actor, actor, MSG_AIM_POINT, (int)&here, 0);
            actor_query_init_ret(&query, 0, &here.v, (float)npc->stats->near_range, 360.0f);
            clear = 0;
            actor_query_set_filter(&query, 4);
            for (found = actor_query_iterate(&query); !clear && found; found = actor_query_iterate(&query)) {
                actor_send_message(found, actor, MSG_AIM_POINT, (int)&other, 0);
                clear = collision_line_clear(&other.v, &here.v);
            }
            if (!clear) {
                npc->health = npc->stats->start_health;
                npc->state = NPC_STATE_GET_UP;
                data->timer = rand_float_range(2.0f, 5.0f);
            } else {
                data->timer = rand_float_range(1.0f, 2.0f);
            }
        }
        break;
    case NPC_STATE_GET_UP:
        if (0.0f < data->timer) {
            data->timer -= FRAME_TIME;
        } else {
            if (actor->anim->clip == 0x13) {
                body_use_cylinder(actor);
                actor_start_clip(actor, 0x22, 0x12);
            }
            if (actor_clip_done(actor)) {
                actor->flags &= 0xfeffffff;
                npc->state = NPC_STATE_IDLE;
            }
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
    case NPC_STATE_HOLD_POSE:
        if (actor->anim->clip == 0x26) {
            actor_start_clip(actor, 0x25, 1);
        } else if (actor->anim->clip == 0x25) {
            if (actor_clip_frame(actor) == 1 && rand_int_range(0, 100) >= 0x60 && anim_clip_lookup(0x26, actor->anim->group)) {
                actor_start_clip(actor, 0x26, 2);
                npc->state_return = NPC_STATE_HOLD_POSE;
                npc->state = NPC_STATE_ONE_SHOT;
            }
        }
        if (!data->script)
            break;
        /* fall into NPC_STATE_SCRIPT */
    case NPC_STATE_SCRIPT: {
        void *script = data->script;
        Actor *result = (Actor *)script_run_actions(actor, script, data->script_count, data->script_mask, &data->script_cursor);

        if (result != actor && script == data->script) {
            data->script = 0;
            if (npc->state == NPC_STATE_SCRIPT) {
                if (data->route_goal != -1) {
                    npc->state = NPC_STATE_ROUTE;
                    if (!result && (data->script_mask & 1))
                        path_node_run_actions(actor, (PathNode *)npc->patrol_target);
                } else {
                    npc->state = NPC_STATE_IDLE;
                }
            }
        }
        if (npc->state != NPC_STATE_SCRIPT_STEP)
            break;
        /* fall into NPC_STATE_SCRIPT_STEP */
    }
    case NPC_STATE_SCRIPT_STEP:
        script_run_actions(actor, data->script, data->script_count, data->script_mask, &data->script_cursor);
        break;
    case NPC_STATE_WAIT: {
        int done = 0;

        if (actor->anim->clip != 0x37 && npc_clip_interruptible(actor))
            npc_start_clip_unless_playing(actor, 1, 0x11);
        if (data->wait_trigger)
            done = trigger_get(data->wait_trigger) != 0;
        if (0.0f < data->timer) {
            data->timer -= FRAME_TIME;
            done = data->timer <= 0.0f;
        } else if (data->timer < 0.0f) {
            data->timer += 1.0f;
            done = 0.0f <= data->timer;
        }
        if (done) {
            npc_set_state(actor, npc->state_return);
            data->wait_trigger = 0;
            data->timer = 0.0f;
        }
        break;
    }
    case NPC_STATE_TALK:
        if (talk_line.active && actor == talk_line.speaker) {
            int clip = npc_talk_clip(actor);

            if (clip) {
                if (clip == 1)
                    npc_start_clip_unless_playing(actor, 1, 0x11);
                else
                    actor_start_clip(actor, clip, 0x12);
            }
        } else if (npc_clip_interruptible(actor)) {
            npc_start_clip_unless_playing(actor, 1, 0x11);
        }
        if (!voice_over_is_playing(data->voice)) {
            npc_set_state(actor, npc->state_return);
            data->wait_trigger = 0;
        }
        break;
    case NPC_STATE_ARM_WEAPON:
        if (data->weapon) {
            if (actor->anim->clip != 0x3a) {
                if (data->arm_state == 2)
                    actor_start_clip(actor, 0x3a, 6);
                else
                    actor_start_clip(actor, 0x3a, 2);
            }
            if (actor_clip_frame(actor) == 20) {
                if (data->arm_state == 2)
                    data->weapon->flags |= 8;
                else
                    data->weapon->flags &= 0xfffffff7;
            }
        }
        if (actor_clip_done(actor)) {
            if (data->arm_state == 2)
                data->arm_state = 3;
            else
                data->arm_state = 0;
            npc->state = NPC_STATE_IDLE;
        }
        break;
    case NPC_STATE_WEAPON_POSE:
        if (actor_clip_done(actor)) {
            if (data->script)
                npc->state = NPC_STATE_SCRIPT;
            else
                npc->state = NPC_STATE_IDLE;
        }
        break;
    case NPC_STATE_ENGAGE:
        if (data->weapon)
            npc_engage_armed(actor);
        else
            npc_engage_unarmed(actor);
        break;
    case NPC_STATE_SHOOT:
        npc_state_shoot(actor);
        break;
    case NPC_STATE_RELOAD:
        if (npc_state_reload(actor)) {
            actor_start_clip(actor, 0x37, 0x41);
            npc->state = NPC_STATE_ENGAGE;
        }
        break;
    case NPC_STATE_KEEP_AWAY:
        npc_state_keep_away(actor);
        break;
    case NPC_STATE_CROUCH:
        npc_state_crouch(actor);
        break;
    case NPC_STATE_MELEE:
        npc_state_melee(actor);
        break;
    }
}
