/* player_state_machine 0x139e10: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since its vectors
 * sit in blocks of their own, its cases stand in the original's order, and the step helpers take their speed before
 * the clip, and it is built as C++).
 * Nick's state machine, run each update: picks up a carried item, counts his timers, runs the upper body, then does
 * the current state (idle, talk, wait, stun, use, melee, walks, turns, ladder, script); at the end plays the breath
 * effect on its timer. */
#define BUILT_AS_CXX
#include "sound.h"
#include "actor_kind.h"
#include "player.h"
#include "path.h"
#include "item.h"
#include "inventory.h"
#include "actor_update.h"
#include "attach.h"
#include "rand.h"
#include "screen.h"
#include "camera_actor.h"
#include "npc.h"
#include "actor.h"
#include "creature.h"
#include "maths.h"

/* the original reaches these gp-relative: this file's own data (OWN; scripts/own_fix.py, 2026-11-21) */
OWN(0x40f74c, float player_stun_timer);
OWN(0x40f750, int player_down_flag);
OWN(0x40f754, float player_cooldown);
OWN(0x40f764, float player_timer_764);

/* A vector as the original keeps one: 16 bytes, the last word unused (inferred: the frame's slots, the actor's fields). */
typedef struct { RwV3d v; float unused; } __attribute__((aligned(16))) PaddedVec;

/* A matrix as the original keeps one: on 16 bytes. */
typedef struct { RwMatrix m; } __attribute__((aligned(16))) AlignedMatrix;

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void add_vec3(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    float x = a->x + b->x;
    float y = a->y + b->y;
    float z = a->z + b->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ void scale_vec3(RwV3d *dst, RwV3d *v, float k)
{
    float x = v->x * k;
    float y = v->y * k;
    float z = v->z * k;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

/* The distance between two points, each copied first. */
static __inline__ float point_distance(RwV3d *p, RwV3d *q)
{
    RwV3d a;
    RwV3d b;

    copy_vec3(&a, p);
    copy_vec3(&b, q);
    return vec3_distance_inline(&a, &b);
}

#define FRAME_STEP 0.033333335f

/* The player's own data block at actor +0x168, only the words this function reads (player.h names them). */
typedef struct PlayerData {
    int template_model;          /* +0x00 Player.template_model (verified) */
    int world_section;           /* +0x04 the world section (verified) */
    unsigned int draw_flags;     /* +0x08 KIND_DATA_ bits (verified: actor_draw) */
    int unknown_0c[2];           /* +0x0c type and spawner words; nothing reads them for the player */
    int spawn_health;               /* +0x14 Player.spawn_health (verified) */
    unsigned int max_health;      /* +0x18 Player.max_health (verified) */
    unsigned int armor_value;      /* +0x1c Player.armor_value (verified) */
    float sight;                 /* +0x20 Player.view_angle (verified) */
    int path_state;              /* +0x24 Player.path_state (verified) */
    int carried_item;            /* +0x28 a declared item to pick up, -1 none */
    int near_range;              /* +0x2c Player.sight_near (verified: message 0x46) */
    int far_range;               /* +0x30 Player.sight_far (verified) */
    unsigned int hit_colour;     /* +0x34 Player.hit_colour (verified) */
    int shadow;                  /* +0x38 shadow mode (verified) */
    float body_mass;             /* +0x3c answered to message 0x74 (verified) */
    int unknown_40[3];           /* +0x40 nothing reads them for the player */
    void *script;                /* +0x4c */
    int script_count;            /* +0x50 */
    int script_cursor;           /* +0x54 */
    int script_flags;            /* +0x58 */
    int unknown_5c;              /* +0x5c nothing reads it for the player */
    float fade_in;               /* +0x60 0..1, how faded in it is (verified: actor_tick_timers) */
    float cooldown;              /* +0x64 falls to 0 (verified: actor_tick_timers) */
    float step_radius;           /* +0x68 */
    int weapon_type;             /* +0x6c */
    Actor *follow;               /* +0x70 Player.watched (verified) */
    Weapon *weapon;              /* +0x74 */
    Actor *listener;             /* +0x78 Player.listener (verified) */
    Actor *item;                 /* +0x7c */
    float timer;                 /* +0x80 */
    int wait_trigger;            /* +0x84 */
    int wait_flags;              /* +0x88 Player.wait_flags (verified) */
    int path_walk;               /* +0x8c nonzero: he walks his route, 0: he runs; set by message 0x3a (verified:
                                  * player_state_machine, path_follow_step) */
    int last_hit_type;           /* +0x90 Player.last_hit_type (verified) */
    Actor *best_light;           /* +0x94 the nearest light (verified: actor_select_lights) */
    Actor *second_light;         /* +0x98 the next one (verified) */
    int voice_over;              /* +0x9c */
    int armed;                   /* +0xa0 */
    int upper_request;           /* +0xa4 */
} PlayerData;

/* The stat block's floats: the speeds this function hands on. */
typedef struct PlayerStats {
    unsigned short max_health;   /* +0x00 ActorArmor.max_health (verified) */
    unsigned short armor;        /* +0x02 ActorArmor.armor (verified) */
    float walk;                  /* +0x04 */
    float run;                   /* +0x08 */
    float back_speed;            /* +0x0c ActorArmor.back_speed (verified use: actor_back_away_step) */
    float turn;                  /* +0x10 */
} PlayerStats;
#define STATS(p) ((PlayerStats *)(p)->stats)

/* His breathing: the words player.h names breath_on, _interval, _jitter and _next, as the one record they are. */
typedef struct Breath {
    int on;
    int interval;
    int jitter;
    int next;
} Breath;
#define BREATH ((Breath *)&breath_on)

/* The talk record: the words player.h names talk_active and talk_voice. */
typedef struct Talk {
    int active;
    int step;                    /* +0x04 LipSync.step (verified: voice_lip_data) */
    int length;                  /* +0x08 LipSync.length (verified) */
    int sound_handle;            /* +0x0c LipSync.handle (verified) */
    int unknown_10;              /* +0x10 nothing reads or writes it (verified: no use) */
    int voice;                   /* +0x14 */
} Talk;
#define TALK ((Talk *)&talk_active)

#define POSITION(a) ((a)->attach ? actor_target_position((a)->attach) : &(a)->pos)

/* o = the way an actor faces: its forward row, or that of what it is attached to. */
static __inline__ void actor_forward(RwV3d *o, Actor *a)
{
    if (a->attach)
        copy_vec3(o, &((RwMatrix *)path_point_position(a->attach))->at);
    else
        copy_vec3(o, &a->forward);
}

void player_state_machine(Player *p)
{
    Actor *actor = &p->actor;
    PlayerData *data = (PlayerData *)ACTOR_DATA(p);

    if (data->carried_item != -1) {
        Weapon *item = (Weapon *)actor_by_decl_index(data->carried_item);

        if (item) {
            item = player_add_inventory_item(p, item);
            data->weapon = item;
            item->actor.flags &= 0xfffffff7;
            data->weapon_type = item->actor.type;
        }
        data->carried_item = -1;
    } else if (data->weapon && (data->weapon->actor.flags & 8) && actor->anim->state != UPPER_DRAW) {
        data->weapon->actor.flags &= 0xfffffff7;
    }
    if (!data->armed)
        player_dodge_timer = 0;
    if (player_cooldown >= 0.0f)
        player_cooldown -= FRAME_STEP;
    if (player_timer_764 != 0.0f)
        player_timer_764 -= FRAME_STEP;
    if (p->state != PLAYER_STUNNED)
        player_upper_update(p);
    if (p->state == PLAYER_ONESHOT_CLIP && actor_clip_done(actor))
        player_ladder_step(p);

    switch (p->state) {
    case PLAYER_IDLE:
        if (data->script) {
            p->state = PLAYER_SCRIPTED;
        } else if (TALK->active && TALK->voice) {
            int clip = player_pick_talk_clip(p);

            if (clip) {
                if (clip == 1)
                    player_start_clip_unless_playing(p, player_pose_clip(p), 0x11);
                else
                    actor_start_clip(actor, clip, 0x12);
                actor->flags &= 0xffbfffff;
            }
        } else {
            player_choose_idle_clip(p);
        }
        break;
    case PLAYER_FOLLOW_PATH:
        if (path_follow_step(actor, data->path_walk))
            player_end_state(p, PLAYER_IDLE);
        player_weapon_hold(p);
        break;
    case PLAYER_PICKUP_ITEM:
        actor_send_message(data->item, actor, MSG_TAKE_ITEM, 0, 0);
        if (actor_is_weapon(data->item) || inventory_is_storable(data->item))
            player_add_inventory_item(p, (Weapon *)data->item);
        p->state_return = PLAYER_IDLE;
        break;
    case PLAYER_MELEE: {
        PaddedVec unused;            /* not used: the original leaves 16 bytes here */
        PaddedVec place;

        if (actor->anim->clip != PLAYER_KICK_CLIP && actor->anim->clip != PLAYER_RIFLE_BUTT_CLIP) {
            PaddedVec here;
            ActorQuery query __attribute__((aligned(16)));
            PaddedVec spot;
            Actor *best;
            Actor *other;
            float nearest;
            float low;
            float high;
            int clip = PLAYER_KICK_CLIP;

            copy_vec3(&place.v, POSITION(actor));
            copy_vec3(&here.v, POSITION(actor));
            actor_query_around(&query, actor, 1.75f, 60.0f);
            nearest = 1.75f;
            best = 0;
            actor_query_set_filter(&query, 4);
            low = here.v.y;
            high = low + 10.0f;
            while ((other = actor_query_iterate(&query)) != 0) {
                copy_vec3(&spot.v, POSITION(other));
                if (spot.v.y + other->height < low || spot.v.y > high)
                    continue;
                {
                    float distance = point_distance(&here.v, &spot.v);

                    if (distance < nearest) {
                        nearest = distance;
                        best = other;
                    }
                }
            }
            if (best) {
                actor_send_message(best, actor, MSG_AIM_POINT, (int)&spot, 0);
                clip = spot.v.y - place.v.y > 1.0f ? PLAYER_RIFLE_BUTT_CLIP : PLAYER_KICK_CLIP;
            }
            actor_start_clip(actor, clip, 0x12);
        }
        if (actor_clip_on_event_frame(actor)) {
            ActorQuery query __attribute__((aligned(16)));
            PaddedVec spot;
            Actor *best;
            Actor *other;
            float nearest;
            float low;
            float high;

            copy_vec3(&place.v, POSITION(actor));
            actor_query_around(&query, actor, 1.75f, 60.0f);
            nearest = 1.75f;
            best = 0;
            actor_query_set_filter(&query, 0x24);
            low = place.v.y;
            high = low + 10.0f;
            while ((other = actor_query_iterate(&query)) != 0) {
                copy_vec3(&spot.v, POSITION(other));
                if (other->kind != KIND_CREATURE && other->kind != KIND_WATER)
                    continue;
                if (spot.v.y + other->height < low || spot.v.y > high)
                    continue;
                {
                    float distance = point_distance(&place.v, &spot.v);

                    if (distance < nearest) {
                        nearest = distance;
                        best = other;
                    }
                }
            }
            if (best) {
                actor_send_message(best, actor, MSG_AIM_POINT, (int)&spot, 0);
                if (best->kind == KIND_WATER) {
                    CreatureHit hit __attribute__((aligned(16)));

                    hit.damage = 100;
                    hit.joint = 0;
                    hit.type = 5;
                    actor_send_message(best, actor, MSG_HIT, (int)&hit, 0);
                    hit.damage = 0;
                    hit.type = 5;
                    hit.joint = 1094;
                    actor_send_message(actor, best, MSG_HIT, (int)&hit, 0);
                } else {
                    if ((actor->anim->clip != PLAYER_RIFLE_BUTT_CLIP) != (spot.v.y - place.v.y > 1.0f)) {
                        CreatureHit hit __attribute__((aligned(16)));

                        hit.damage = 0;
                        hit.type = 12;
                        hit.joint = 0;
                        actor_send_message(best, actor, MSG_HIT, (int)&hit, 0);
                        if (best->type != 0x19) {
                            hit.damage = 10;
                            hit.type = 14;
                            actor_send_message(best, actor, MSG_HIT, (int)&hit, 0);
                        }
                    }
                }
            }
        }
        break;
    }
    case PLAYER_PICKUP_WEAPON:
        if (actor->anim->clip != PLAYER_PICKUP_CLIP)
            actor_start_clip(actor, PLAYER_PICKUP_CLIP, 0x12);
        if (actor_clip_on_event_frame(actor)) {
            actor_detach_stub(data->item);
            actor_send_message(data->item, actor, MSG_TAKE_ITEM, 0, 0);
            if (data->item->kind == KIND_WEAPON)
                data->weapon = (Weapon *)data->item;
        }
        if (actor_clip_done(actor))
            player_end_state(p, PLAYER_IDLE);
        break;
    case PLAYER_DROP_ITEM: {
        PaddedVec zero;
        PaddedVec grip;
        PaddedVec half;
        PaddedVec forward;
        RwV3d *place;

        zero.v.x = 0.0f;
        zero.v.y = 0.0f;
        zero.v.z = 0.0f;
        place = POSITION(actor);
        actor_forward(&forward.v, actor);
        scale_vec3(&half.v, &forward.v, 0.5f);
        add_vec3(&grip.v, place, &half.v);
        player_weapon_grip_fallback((Weapon *)data->item, &grip, &zero);
        data->item->flags &= 0xfffffff7;
        actor_send_message(data->item, actor, MSG_START, 0, 0);
        data->weapon = 0;
        p->state = PLAYER_IDLE;
        break;
    }
    case PLAYER_WEAPON_POSE:
        actor->flags &= 0xffbfffff;
        if (actor->anim->clip != player_pose_clip(p)) {
            if (actor->anim->clip == 0x95 || actor->anim->clip == 0x9d || actor->anim->clip == 0x96
                || actor->anim->clip == 0x97 || actor->anim->clip == 0x2a || actor->anim->clip == 0x35
                || actor->anim->clip == 0x98 || actor->anim->clip == 0x9b || actor->anim->clip == 0xc9
                || actor->anim->clip == 0xc8 || actor->anim->clip == PLAYER_KICK_CLIP
                || actor->anim->clip == PLAYER_RIFLE_BUTT_CLIP || actor->anim->clip == 0xe8
                || actor->anim->clip == 0xe9 || actor->anim->clip == 0xe6 || actor->anim->clip == 0xe7
                || actor->anim->state == UPPER_RELOAD_PENDING)
                actor_start_clip(actor, player_pose_clip(p), 0x40);
            else
                actor_start_clip(actor, player_pose_clip(p), 1);
        }
        break;
    case PLAYER_WALK:
        actor_step_walk_clip(actor, STATS(p)->walk, player_walk_clip(p));
        break;
    case PLAYER_SIDE_STEP_LEFT:
        actor_play_and_slide(actor, 0xc9, -STATS(p)->run);
        break;
    case PLAYER_SIDE_STEP_RIGHT:
        actor_play_and_slide(actor, 0xc8, STATS(p)->run);
        break;
    case PLAYER_RUN_FORWARD:
        actor_step_run_clip(actor, STATS(p)->run, player_run_clip(p));
        break;
    case PLAYER_STICK_MOVE: {
        float push = player_stick_magnitude() * actor->anim->rate;

        move_blend(actor, STATS(p)->walk, STATS(p)->run, push, player_walk_clip(p), player_run_clip(p));
        break;
    }
    case PLAYER_SIDESTEP:
        player_sidestep(p, sidestep_direction, STATS(p)->walk);
        if (!collision_player_probe(p, 0.0f))
            player_end_state(p, PLAYER_IDLE);
        break;
    case PLAYER_FINE_LEFT:
        actor_play_and_turn_in_place(actor, STATS(p)->turn, player_turn_0d_clip(p));
        break;
    case PLAYER_FINE_RIGHT:
        actor_play_and_turn_in_place_reverse(actor, STATS(p)->turn, player_turn_0e_clip(p));
        break;
    case PLAYER_TURN_TO_ACTOR:
        if (actor_turn_toward_point(actor, POSITION(p->target), 0))
            player_end_state(p, PLAYER_IDLE);
        player_weapon_hold(p);
        break;
    case PLAYER_QUICK_TURN:
        actor_play_and_turn(actor, STATS(p)->turn, player_quick_turn_clip(p));
        if (actor_clip_done(actor))
            player_end_state(p, PLAYER_IDLE);
        break;
    case PLAYER_WALK_BACK:
        actor_play_and_back_step(actor, STATS(p)->walk, player_walk_back_clip(p));
        break;
    case 4:
        /* what sets this state is open; the clip is the name table's ANIM_IDLE_DAZED */
        actor_start_clip(actor, 0xb, 0x11);
        actor->flags |= 0x400000;
        p->state = PLAYER_ONESHOT_CLIP;
        break;
    case 9:
        /* what sets this state is open; the port's table calls it "(scripted)" (clip 0x6c) */
        actor_start_clip(actor, 0x6c, 0x12);
        p->state_return = PLAYER_IDLE;
        p->state = PLAYER_ONESHOT_CLIP;
        break;
    case PLAYER_UPPER_ONCE:
        if (actor->anim->clip == PLAYER_USE_MEDIUM_RIFLE_CLIP) {
            if (actor_clip_done(actor))
                player_end_state(p, PLAYER_IDLE);
        } else if (actor->anim->state == UPPER_DRAW) {
            if (data->upper_request != 3 && data->upper_request)
                break;
            if (data->upper_request == 3) {
                data->weapon = 0;
                data->upper_request = 0;
            }
            player_end_state(p, PLAYER_IDLE);
        } else if (actor_upper_done(actor)) {
            player_end_state(p, PLAYER_IDLE);
        }
        break;
    case PLAYER_ONESHOT_CLIP:
        if (actor->anim->clip == PLAYER_LADDER_CLIP && actor_clip_frame(actor) == 0x5c) {
            data->timer -= 1.0f;
            if (data->timer < 1.0f) {
                actor->anim->playing = 0;
                player_ladder_step(p);
            }
        }
        break;
    case PLAYER_DEAD:
        player_aim_flag_730 = PLAYER_AIM_OFF;
        break;
    case PLAYER_PATH_RUN:
        if (path_follow_step(actor, 0))
            player_end_state(p, PLAYER_IDLE);
        break;
    case PLAYER_PATH_WALK:
        if (path_follow_step(actor, 1))
            player_end_state(p, PLAYER_IDLE);
        break;
    case PLAYER_MOVE_RUN:
        if (path_step_run(actor, (PathNode *)&p->move_target, data->step_radius))
            player_end_state(p, PLAYER_IDLE);
        break;
    case PLAYER_MOVE_WALK:
        if (path_step_walk(actor, (RwV3d *)&p->move_target, data->step_radius))
            player_end_state(p, PLAYER_IDLE);
        break;
    case PLAYER_USE_HIGH:
    case PLAYER_USE_LOW: {
        int clip = p->state == PLAYER_USE_LOW ? PLAYER_USE_LOW_CLIP : PLAYER_USE_HIGH_CLIP;

        if (actor->anim->clip != clip)
            actor_start_clip(actor, clip, 0x12);
    }
    case PLAYER_USE_MEDIUM:
    case PLAYER_USE_MEDIUM_ALT:
        if (data->item && actor_clip_on_event_frame(actor))
            actor_send_message(data->item, actor, MSG_START, p->state == PLAYER_USE_MEDIUM_ALT, 0);
        if (actor_clip_done(actor))
            p->state = PLAYER_IDLE;
        break;
    case PLAYER_WAIT: {
        int done = 0;

        if (actor->anim->clip != PLAYER_LOOK_BACK_CLIP)
            player_start_clip_unless_playing(p, player_pose_clip(p), 0x11);
        if (data->wait_trigger)
            done = trigger_get(data->wait_trigger) != 0;
        if (data->timer > 0.0f) {
            data->timer -= FRAME_STEP;
            done = data->timer <= 0.0f;
        } else if (data->timer < 0.0f) {
            data->timer += 1.0f;
            done = data->timer >= 0.0f;
        }
        if (done) {
            player_end_state(p, p->state_return);
            data->timer = 0.0f;
        }
        break;
    }
    case PLAYER_VOICE_WAIT:
        if (actor->anim->clip != PLAYER_LOOK_BACK_CLIP) {
            if (TALK->voice) {
                int clip = player_pick_talk_clip(p);

                if (clip) {
                    if (clip == 1)
                        player_start_clip_unless_playing(p, player_pose_clip(p), 0x11);
                    else
                        actor_start_clip(actor, clip, 0x12);
                }
            } else {
                player_start_clip_unless_playing(p, player_pose_clip(p), 0x11);
            }
        }
        if (!voice_over_is_playing(data->voice_over))
            player_end_state(p, p->state_return);
        break;
    case PLAYER_HELD_POSE:
        if ((!(actor->flags & 0x400000) || actor_clip_done(actor)) && data->script)
            player_run_pending_actions(p);
        break;
    case PLAYER_TYPING_WAIT:
        if (actor->anim->mode & 0x200) {
            data->timer -= 1.0f;
            if (data->timer <= 0.0f) {
                actor_start_clip(actor, PLAYER_TYPING_CLIP, 6);
                p->state = PLAYER_ONESHOT_CLIP;
            }
        }
        break;
    case PLAYER_SCRIPTED:
        player_run_pending_actions(p);
        if (p->state != PLAYER_SCRIPT_ACTIONS)
            break;
    case PLAYER_SCRIPT_ACTIONS:
        script_run_actions(actor, data->script, data->script_count, data->script_flags, &data->script_cursor);
        break;
    case PLAYER_STUNNED:
        data->armed = 0;
        if (!player_down_flag) {
            actor_start_clip(actor, PLAYER_STUN_CLIP, 0x11);
            player_down_flag = 1;
        } else if (player_down_flag == 1) {
            player_stun_timer -= FRAME_STEP;
            if (player_stun_timer <= 0.0f) {
                actor_start_clip(actor, PLAYER_GETUP_CLIP, 0x12);
                actor->flags |= 0x400000;
                player_down_flag = 2;
            }
        } else if (player_down_flag == 2 && actor_clip_done(actor)) {
            p->state = PLAYER_IDLE;
            player_down_flag = 0;
        }
        break;
    case PLAYER_HIT_REACTION:
        if (actor_clip_done(actor)) {
            if (p->state_return == PLAYER_STICK_MOVE)
                p->state_return = PLAYER_IDLE;
            if (actor->anim->clip >= PLAYER_HIT_CLIP_FIRST && actor->anim->clip <= PLAYER_HIT_CLIP_FIRST + 3) {
                if (p->health <= 0)
                    actor_start_clip(actor, actor->anim->clip + 8, 2);
                else
                    actor_start_clip(actor, actor->anim->clip + 4, 2);
                actor->flags |= 0x400000;
                p->state = PLAYER_ONESHOT_CLIP;
            } else {
                player_ladder_step(p);
            }
        }
        break;
    }

    if (BREATH->on && BREATH->next == (int)update_counter) {
        AlignedMatrix head;

        if (actor_joint_world_matrix(actor, 3000, &head.m) && effect_container)
            effect_start(actor, effect_container->breath_effect, 0, 1, 0.0f, 3000);
        BREATH->next = BREATH->next + (rand_index(BREATH->jitter << 1) - BREATH->jitter + BREATH->interval);
        if (BREATH->next <= (int)update_counter)
            BREATH->next++;
    }
}
