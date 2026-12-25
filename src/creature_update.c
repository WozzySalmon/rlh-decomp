/* creature_update 0x123938: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since the state is
 * switched on unsigned, its cases stand in the original's order, and the data block is read through its own base).
 * One update of a creature. The first-update housekeeping (AI record, formation, timeout, regeneration, timers,
 * death), the boss behaviours, then the AI state machine: one case per state (Creature.state), each a step of a
 * walk, a clip, an attack or a script, ending by setting the next state. Every case returns; the ones that finish a
 * walk set CREATURE_STATE_IDLE. Labels: verified from the disassembly unless marked. */
#include "script.h"
#include "actor_kind.h"
#include "sound.h"
#include "creature_update.h"
#include "anim.h"
#include "screen.h"
#include "maths.h"
#include "trigger.h"
#include "path.h"
#include "gameplay.h"
#include "weapon.h"

/* A vector as the original keeps one: 16 bytes, the last word unused (inferred: the frame's slots, the actor's fields). */
typedef struct { RwV3d v; float unused; } __attribute__((aligned(16))) PaddedVec;

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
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

#define STEP 0.033333335f                                 /* 1/30 second */
#define POSITION(a) ((a)->attach ? actor_target_position((a)->attach) : &(a)->pos)

/* The creature's own data block at actor +0x168, only the words this function reads (creature.h names them). */
typedef struct CreatureData {
    void *template_model;        /* +0x00 a pointer, or some type other than int (verified: the order of its loads) */
    int section;                 /* +0x04 (+0x16c) Creature.section; not read here (verified layout) */
    int life_flags;              /* +0x08 */
    int template_type;           /* +0x0c (+0x174) Creature.template_type; not read here (verified layout) */
    int spawner;                 /* +0x10 */
    int spawn_health;            /* +0x14 (+0x17c) Creature.spawn_health; not read here (verified layout) */
    unsigned int full_health;    /* +0x18 */
    int armor_value;             /* +0x1c (+0x184) Creature.armor_value */
    float sight;                 /* +0x20 (+0x188) Creature.view_angle */
    int route_index;             /* +0x24 -1 none */
    int weapon_decl;             /* +0x28 (+0x190) Creature.weapon_decl */
    unsigned int near_range;     /* +0x2c (+0x194) Creature.near_range */
    unsigned int far_range;      /* +0x30 (+0x198) Creature.far_range */
    unsigned int spray_colour;   /* +0x34 (+0x19c) Creature.spray_colour */
    int shadow_type;             /* +0x38 (+0x1a0) Creature.shadow_type */
    float mass;                  /* +0x3c (+0x1a4) Creature.mass */
    void *death_effect;          /* +0x40 the same */
    int burst_effect;            /* +0x44 (+0x1ac) Creature.burst_effect */
    int swap_model;              /* +0x48 (+0x1b0) Creature.swap_model */
    void *actions;               /* +0x4c */
    int actions_count;           /* +0x50 */
    int actions_cursor;          /* +0x54 */
    int actions_mask;            /* +0x58 */
    AttackRecord *attack;        /* +0x5c */
    char unknown_60[0x04];       /* +0x60 not read here */
    float stun_buildup;          /* +0x64 (+0x1cc) Creature.stun_buildup */
    float reach;                 /* +0x68 the radius / speed a walk state is given */
    int weapon_type;             /* +0x6c (+0x1d4) Creature.weapon_type */
    Actor *watched;              /* +0x70 (+0x1d8) Creature.watched */
    Actor *weapon;               /* +0x74 (+0x1dc) Creature.weapon */
    Actor *listener;             /* +0x78 (+0x1e0) Creature.listener */
    Actor *held_item;            /* +0x7c */
    float wait;                  /* +0x80 */
    int hold_trigger;            /* +0x84 */
    int hold_flags;              /* +0x88 (+0x1f0) Creature.hold_flags; not read here (verified layout) */
    int route_mode;              /* +0x8c */
    int last_hit_type;           /* +0x90 (+0x1f8) Creature.last_hit_type */
    char unknown_94[0x08];       /* +0x94 not read here */
    int voice_handle;            /* +0x9c */
    int enable_flag;             /* +0xa0 */
    float gun_damage_scale;      /* +0xa4 */
    int voice_line_0;            /* +0xa8 (+0x210) Creature.voice_line_0 */
    int voice_line_1;            /* +0xac (+0x214) Creature.voice_line_1 */
    int voice_line_2;            /* +0xb0 (+0x218) Creature.voice_line_2 */
    int regen_percent;           /* +0xb4 */
    int regen_amount;            /* +0xb8 */
    int down_duration;           /* +0xbc (+0x224) Creature.down_duration */
    int down_hit_duration;       /* +0xc0 (+0x228) Creature.down_hit_duration */
    int always_update;           /* +0xc4 (+0x22c) Creature.always_update */
    int formation_index;         /* +0xc8 */
    int gibbed;                  /* +0xcc (+0x234) Creature.gibbed; not read here (verified layout) */
    int ai_flags;                /* +0xd0 */
    int state_data;              /* +0xd4 (+0x23c) Creature.state_data (verified: creature_update) */
    int health;                  /* +0xd8 */
    float down_timer;            /* +0xdc (+0x244) Creature.down_timer; not read here (verified layout) */
    float pause;                 /* +0xe0 */
    AiRecord *ai;                /* +0xe4 */
    float timer;                 /* +0xe8 */
} CreatureData;

/* The health a creature heals itself up to. */
#define REGEN_LIMIT(d) ((float)(d)->full_health * ((float)(d)->regen_percent * 0.01f))
#define SMALLER(a, b) ((a) < (b) ? (a) : (b))

/* The weapon's own data block at actor +0x168, only the two words scaled here. */
typedef struct WeaponWords {
    int model;                   /* +0x00 (+0x168) Weapon.model */
    char unknown_04[0x08];       /* +0x04 not read here */
    int kind;                    /* +0x0c (+0x174) Weapon.kind */
    char unknown_10[0x04];       /* +0x10 not read here */
    int stack_count;             /* +0x14 (+0x17c) Weapon.stack_count */
    float pickup_size;           /* +0x18 (+0x180) Weapon.pickup_size */
    unsigned int mode_flags;     /* +0x1c (+0x184) Weapon.mode_flags */
    unsigned int tint;           /* +0x20 (+0x188) Weapon.tint */
    int ammo;                    /* +0x24 (+0x18c) Weapon.ammo */
    int cost;                    /* +0x28 (+0x190) Weapon.cost */
    int damage;                  /* +0x2c */
    int hit_kind;                /* +0x30 (+0x198) Weapon.hit_kind */
    float lock_range;            /* +0x34 (+0x19c) Weapon.lock_range */
    float blast_radius;          /* +0x38 (+0x1a0) Weapon.inner_radius */
    float blast_falloff;         /* +0x3c (+0x1a4) Weapon.falloff */
    float fire_rate;             /* +0x40 (+0x1a8) Weapon.fire_rate */
    int capacity;                /* +0x44 (+0x1ac) Weapon.capacity */
    int burst_limit;             /* +0x48 (+0x1b0) Weapon.burst_limit */
    float fire_range;            /* +0x4c (+0x1b4) Weapon.fire_range */
    int shell_kind;              /* +0x50 (+0x1b8) Weapon.projectile_type */
    char unknown_54[0x04];       /* +0x54 not read here */
    int alt_cost;                /* +0x58 (+0x1c0) Weapon.alt_cost */
    int alt_damage;              /* +0x5c */
} WeaponWords;

void creature_update(Actor *actor)
{
    Creature *c = (Creature *)actor;
    CreatureData *data = (CreatureData *)ACTOR_DATA(actor);
    AiRecord *ai;
    AiInfo *info;

    if (c->flags & 2) {
        if (data->ai == 0)
            data->ai = creature_ai_record(c->type, c->anim->group);
        if (data->formation_index >= 0 && !creature_join_formation(c))
            data->formation_index = -1;
    }
    if (data->life_flags & 0x10000000)
        creature_timeout_delete(c);
    c->flags2 &= 0xfffff9ff;
    if (c->state != CREATURE_STATE_MELEE && c->target)
        actor_send_message(c->target, actor, 0x4a, 0, 0);
    if (!trigger_get(data->enable_flag)) {
        creature_set_clip(c, 1, 0x11);
        return;
    }
    ai = data->ai;
    info = ai->info;
    if (data->regen_amount && !(update_counter % 30)
        && c->state != CREATURE_STATE_KNOCKED && c->state != CREATURE_STATE_SIDE_HIT && c->state != CREATURE_STATE_GET_UP
        && (float)data->health < REGEN_LIMIT(data))
        data->health = SMALLER((float)(data->health + data->regen_amount), REGEN_LIMIT(data));
    if (data->timer > 0.0f)
        data->timer -= STEP;
    if (c->health <= 0 && !(c->state & CREATURE_STATE_DEAD_MASK)) {
        creature_enter_dead_state(c);
    } else if (ai->mode == 3) {
        int handled = 0;

        switch (c->anim->group) {
        case 0x57:
            handled = boss57_update(c, boss_stage);
            break;
        case 0x58:
            handled = boss58_update(c, boss_stage);
            break;
        case 0x5a:
            handled = boss5a_update(c, boss_stage);
            break;
        case 0x5b:
            handled = boss_bfg_behaviour(c, boss_stage);
            break;
        case 0x5c:
            handled = boss5c_update(c, boss_stage);
            break;
        case 0x5e:
            handled = boss5e_update(c, boss_stage);
            break;
        }
        if (handled)
            return;
    }
    switch ((unsigned int)c->state) {
    case CREATURE_STATE_IDLE:
    case CREATURE_STATE_GUARD_INACTIVE:
    case CREATURE_STATE_GUARD_READY:
        creature_idle_update(c);
        break;
    case CREATURE_STATE_ATTACK:
        if (info->flags & 0x40) {
            if (creature_hunt_step(c)) {
                if (c->anim && c->anim->clip != 0xa9) {
                    AttackRecord *rec = creature_attack_by_index(c->type, creature_pod_attacks, actor->model, 0);

                    if (!rec) {
                        c->state = CREATURE_STATE_SELF_DESTRUCT;
                        data->timer = 1.0f;
                        break;
                    }
                    actor_start_clip(actor, rec->clip, 0x12);
                    data->timer = anim_clip_length(c->anim) + 1.0f;
                    c->anim->root_scale = 0.0f;
                }
                c->state = CREATURE_STATE_SELF_DESTRUCT;
                c->flags2 |= 0x10000;
            }
        } else if (!(info->flags & 0x1f)) {
            creature_flee_or_hold(c);
        } else if (creature_sight(c)) {
            if (!data->attack) {
                c->state = CREATURE_STATE_IDLE;
            } else if (creature_gun_ready(c)) {
                actor_start_clip(actor, data->attack->clip, ((int *)data->attack)[5] == 6 ? 0x401 : 2);
                c->state = CREATURE_STATE_MELEE;
                c->flags2 &= 0xffffbfff;
            } else if (c->anim && c->anim->clip == 0x36) {
                actor_start_clip(actor, 0x9b, 1);
            }
        }
        break;
    case CREATURE_STATE_MELEE:
        creature_melee_hit(c);
        break;
    case CREATURE_STATE_SEARCH:
        creature_search(c);
        break;
    case CREATURE_STATE_GO_TO_GOAL:
        if (!creature_find_attack_target(c) && !actor_follow_route_to_point(actor, &c->move_target))
            creature_set_state(c, CREATURE_STATE_IDLE);
        break;
    case CREATURE_STATE_ROUTE:
        if (!creature_find_attack_target(c) && path_follow_step(actor, data->route_mode))
            creature_set_state(c, CREATURE_STATE_IDLE);
        break;
    case CREATURE_STATE_ALERT_CLIP:
        if (actor_clip_done(actor)) {
            if (c->target)
                creature_set_state(c, CREATURE_STATE_ATTACK);
            else
                creature_set_state(c, CREATURE_STATE_IDLE);
        }
        break;
    case CREATURE_STATE_KNOCKED:
        creature_reaction_update(c, 0, 1);
        break;
    case CREATURE_STATE_SIDE_HIT:
        creature_reaction_update(c, 1, 1);
        break;
    case CREATURE_STATE_STAGGER:
        creature_reaction_update(c, 1, 0);
        break;
    case CREATURE_STATE_LIGHT_HIT:
    case CREATURE_STATE_GET_UP:
        if (actor_clip_done(actor)) {
            c->anim->rate = 1.0f;
            if (c->prev_state == CREATURE_STATE_LIGHT_HIT || c->prev_state == CREATURE_STATE_NONE || c->prev_state == CREATURE_STATE_STAGGER)
                creature_set_state(c, CREATURE_STATE_IDLE);
            else
                creature_set_state(c, c->prev_state);
        }
        break;
    case CREATURE_STATE_ALARM:
        creature_alert(c);
        break;
    case CREATURE_STATE_WALK_CLIP:
        actor_step_walk_clip(actor, c->armor->walk_speed, 0x29);
        break;
    case CREATURE_STATE_RUN_CLIP:
        actor_step_run_clip(actor, c->armor->run_speed, 0x2a);
        break;
    case CREATURE_STATE_TURN:
        actor_play_and_turn_in_place(actor, c->armor->turn_rate, 0x12);
        break;
    case CREATURE_STATE_TURN_BACK:
        actor_play_and_turn_in_place_reverse(actor, c->armor->turn_rate, 0x11);
        break;
    case CREATURE_STATE_TURN_TO_POINT:
        if (actor_turn_toward_point(actor, &c->move_target, 0))
            c->state = CREATURE_STATE_IDLE;
        break;
    case CREATURE_STATE_TURN_TO_TARGET:
        if (!c->target || actor_turn_toward_point(actor, POSITION(c->target), 0)) {
            creature_set_clip(c, 1, 0x11);
            creature_set_state(c, CREATURE_STATE_IDLE);
        }
        break;
    case CREATURE_STATE_DEATH_CLIP:
        data->state_data = 0;
        c->anim->upper_playing = 0;
        if (actor_clip_done(actor)) {
            Actor *owner = actor->owner;
            AiInfo *record;

            if (owner && owner->kind == KIND_SCOUT_SPAWNER && ACTOR_FIELD(owner, Actor *, 0x1d8) == actor)
                creature_place_pods(owner);
            record = creature_ai_record(c->type, c->anim->group)->info;
            if (!(c->flags2 & 0x40) || c->anim->clip == 0xdf) {
                c->flags &= 0xfeffffff;
                if (data->death_effect && c->anim->clip != 0xdf)
                    effect_start(actor, (int)data->death_effect, POSITION(actor), 0, 0.0f, 0);
            } else if ((int)record->flags < 0) {
                c->state = CREATURE_STATE_DEAD_FADE;
                creature_self_destruct(c);
            } else {
                c->state = CREATURE_STATE_DEAD;
            }
        }
        break;
    case CREATURE_STATE_ROUTE_RUN:
        if (path_follow_step(actor, 0))
            c->state = CREATURE_STATE_IDLE;
        break;
    case CREATURE_STATE_ROUTE_WALK:
        if (path_follow_step(actor, 1))
            c->state = CREATURE_STATE_IDLE;
        break;
    case CREATURE_STATE_WAIT:
        if ((c->flags2 & 0x1000000) && actor_clip_on_event_frame(actor))
            creature_queued_shake(c);
        if (c->anim->clip == 0xd0) {
            if (actor_clip_frame(actor) == (int)(anim_clip_length(c->anim) * 30.0f)) {
                data->wait -= 1.0f;
                if (data->wait < 1.0f) {
                    c->anim->playing = 0;
                    creature_set_state(c, c->prev_state);
                }
            }
        } else if (actor_clip_done(actor)) {
            creature_set_state(c, c->prev_state);
        }
        break;
    case CREATURE_STATE_DEAD_FADE:
        creature_dead_fade_step(c);
        break;
    case CREATURE_STATE_ACTIONS: {
        void *actions = data->actions;
        Actor *result = (Actor *)script_run_actions(actor, actions, data->actions_count, data->actions_mask, &data->actions_cursor);

        if (result != actor && actions == data->actions) {
            data->actions = 0;
            if (c->state == CREATURE_STATE_ACTIONS) {
                if (data->route_index != -1) {
                    c->state = CREATURE_STATE_ROUTE;
                    if (!result && (data->actions_mask & 1))
                        path_node_run_actions(actor, (PathNode *)c->route_goal);
                } else if (c->prev_state == CREATURE_STATE_GUARD_INACTIVE) {
                    c->state = c->prev_state;
                } else if (c->prev_state == CREATURE_STATE_GUARD_READY) {
                    c->state = c->prev_state;
                } else {
                    c->state = CREATURE_STATE_IDLE;
                }
            }
        }
        break;
    }
    case CREATURE_STATE_WAIT_TRIGGER: {
        int done = 0;

        if (c->anim->clip != 0xa9)
            creature_set_clip(c, 1, 0x11);
        if (data->hold_trigger)
            done = trigger_get(data->hold_trigger) != 0;
        if (data->wait > 0.0f) {
            data->wait -= STEP;
            done = data->wait <= 0.0f;
        } else if (data->wait < 0.0f) {
            data->wait += 1.0f;
            done = data->wait >= 0.0f;
        }
        if (done) {
            creature_set_state(c, c->prev_state);
            data->hold_trigger = 0;
            data->wait = 0.0f;
        }
        break;
    }
    case CREATURE_STATE_VOICE:
        if (c->anim->clip != 0xa9)
            creature_set_clip(c, 1, 0x11);
        if (!voice_over_is_playing(data->voice_handle)) {
            creature_set_state(c, c->prev_state);
            data->hold_trigger = 0;
        }
        break;
    case CREATURE_STATE_WALK_PATH:
        if (path_step_walk(actor, &c->move_target, data->reach))
            creature_set_state(c, CREATURE_STATE_IDLE);
        break;
    case CREATURE_STATE_WALK_TO_POINT:
        if (actor_walk_until_distance(actor, &c->move_target, data->reach))
            creature_set_state(c, CREATURE_STATE_IDLE);
        break;
    case CREATURE_STATE_RUN_PATH:
        if (path_step_run(actor, (PathNode *)&c->move_target, data->reach))
            creature_set_state(c, CREATURE_STATE_IDLE);
        break;
    case CREATURE_STATE_KEEP_AWAY:
        if (actor_keep_away(actor, &c->move_target, data->reach))
            creature_set_state(c, CREATURE_STATE_IDLE);
        break;
    case CREATURE_STATE_KEEP_AWAY_ATTACK:
        if (actor_keep_away(actor, &c->move_target, data->reach)) {
            if (c->target)
                creature_attack_target(c, c->target);
            else
                creature_set_state(c, CREATURE_STATE_IDLE);
        }
        break;
    case CREATURE_STATE_MOVE_DIRECT:
        if (actor_move_direct(actor, &c->move_target, data->reach))
            creature_set_state(c, CREATURE_STATE_IDLE);
        break;
    case CREATURE_STATE_CALL_FOR_HELP:
        creature_follow_path_target(c);
        break;
    case CREATURE_STATE_LEAP:
    case CREATURE_STATE_JUMP:
        creature_jump_update(c);
        break;
    case CREATURE_STATE_FALL:
        if (actor_clip_done(actor)) {
            body_enable_collision(actor);
            if (c->health > 0) {
                creature_set_state(c, CREATURE_STATE_IDLE);
            } else {
                int clip = creature_start_death_clip(c);

                if (clip)
                    actor_start_clip(actor, clip, 0x12);
                c->state = CREATURE_STATE_DEATH_CLIP;
                if (c->body)
                    c->body[5] = 0;
            }
        }
        break;
    case CREATURE_STATE_GUARD_ENTER:
        if (actor_clip_done(actor)) {
            actor_start_clip(actor, 0xa9, 0x11);
            creature_set_state(c, CREATURE_STATE_GUARD_READY);
        }
        break;
    case CREATURE_STATE_HEAL:
        if (c->health == c->armor->max_health) {
            creature_set_state(c, CREATURE_STATE_IDLE);
            if (data->ai == (AiRecord *)&creature_default_ai_record)
                data->ai = creature_ai_record(c->type, c->anim->group);
        }
        break;
    case CREATURE_STATE_USE_ITEM:
    case CREATURE_STATE_USE_ITEM_ALT:
        if (c->anim->clip != 0x7b)
            actor_start_clip(actor, 0x7b, 0x12);
        if (actor_clip_on_event_frame(actor)) {
            if (data->held_item)
                actor_send_message(data->held_item, actor, MSG_START, c->state == CREATURE_STATE_USE_ITEM_ALT, 0);
            c->state = CREATURE_STATE_WAIT;
            c->prev_state = CREATURE_STATE_IDLE;
        }
        break;
    case CREATURE_STATE_WEAPON_USE:
        if (c->anim->clip != 0x62)
            actor_start_clip(actor, 0x62, 0x12);
        if (actor_clip_on_event_frame(actor)) {
            if (data->held_item->type == 0x3b) {
                actor_send_message(data->held_item, actor, 0x4e, 0, 0);
            } else {
                actor_send_message(data->held_item, actor, MSG_TAKE_ITEM, 0, 0);
                creature_attach_weapon(c, data->held_item, c->type == 0x1f ? 0x3fc : 0x433);
                if (actor_is_weapon(data->held_item)) {
                    WeaponWords *w = (WeaponWords *)ACTOR_DATA(data->held_item);

                    w->damage = (int)((float)w->damage * data->gun_damage_scale * creature_damage_factor((int)data->template_model) + 0.5f);
                    w->alt_damage = (int)((float)w->alt_damage * data->gun_damage_scale * creature_damage_factor((int)data->template_model) + 0.5f);
                }
                c->prev_state = CREATURE_STATE_IDLE;
            }
        }
        if (actor_clip_done(actor))
            creature_set_state(c, c->prev_state);
        break;
    case CREATURE_STATE_FLEE:
        if (c->anim->clip != 0xe5) {
            actor_start_clip(actor, 0xe5, 0x11);
        } else if (c->anim->frame > c->anim->record->loop_frame) {
            data->pause -= STEP;
            if (data->pause >= 0.0f) {
                c->flags2 |= 0x200;
                if (c->target) {
                    PaddedVec aim;

                    copy_vec3(&aim.v, POSITION(c->target));
                    actor_turn_at_rate(actor, &aim.v, 0, c->armor->turn_rate);
                }
            } else {
                int close = 0;

                data->timer = 3.0f;
                if (c->target) {
                    PaddedVec from;
                    PaddedVec to;

                    copy_vec3(&from.v, POSITION(actor));
                    copy_vec3(&to.v, POSITION(c->target));
                    close = point_distance(&from.v, &to.v) < 5.0f;
                }
                if (close) {
                    creature_attack_target(c, c->target);
                } else {
                    creature_play_alert_clip(c, 100);
                    data->ai_flags |= 1;
                }
            }
        }
        break;
    case CREATURE_STATE_DODGE:
        if (actor_clip_done(actor)) {
            data->timer = 3.0f;
            if (c->target) {
                data->ai_flags |= 1;
                creature_set_state(c, CREATURE_STATE_ATTACK);
            } else {
                creature_set_state(c, CREATURE_STATE_IDLE);
            }
        } else {
            c->flags2 |= 0x400;
            if (c->target) {
                PaddedVec aim;

                c->flags2 |= 0x40000000;
                copy_vec3(&aim.v, POSITION(c->target));
                actor_turn_at_rate(actor, &aim.v, 0, c->armor->turn_rate);
            }
        }
        break;
    case CREATURE_STATE_JUMP_BACK:
        if (c->anim->clip != 0x8f) {
            actor_start_clip(actor, 0x8f, 0x12);
        } else if (actor_clip_done(actor)) {
            c->state = CREATURE_STATE_WAIT_ATTACK;
            data->pause = 0.5f;
        }
        break;
    case CREATURE_STATE_WAIT_ATTACK:
        if (c->anim->clip != 1) {
            actor_start_clip(actor, 1, 0x11);
        } else {
            data->pause -= STEP;
            if (data->pause <= 0.0f) {
                if (c->target)
                    creature_set_state(c, CREATURE_STATE_ATTACK);
                else
                    creature_set_state(c, CREATURE_STATE_IDLE);
            }
        }
        break;
    case CREATURE_STATE_AMBUSH_RUN:
        creature_ambush_run(c);
        break;
    case CREATURE_STATE_AMBUSH:
    case CREATURE_STATE_AMBUSH_COVER:
    case CREATURE_STATE_AMBUSH_BEHIND:
        creature_ambush_wait(c);
        break;
    case CREATURE_STATE_COVER_SHOOT:
        creature_cover_shoot(c);
        break;
    case CREATURE_STATE_SELF_DESTRUCT:
        if (data->timer <= 0.0f || c->health <= 1) {
            if (data->spawner && !(c->flags2 & 0x10000000))
                creature_spawned_count--;
            creature_death_blast(c);
            c->state = CREATURE_STATE_DEAD;
            actor_delete(actor);
        }
        break;
    case CREATURE_STATE_FORMATION:
        creature_formation_step(c);
        break;
    case CREATURE_STATE_PATROL_ATTACK:
        creature_patrol_attack(c);
        break;
    case CREATURE_STATE_LOOK_AROUND:
        creature_look_around(c);
        break;
    case CREATURE_STATE_NONE:
    case CREATURE_STATE_LIE_DOWN:
    case CREATURE_STATE_DEAD:
        break;
    }
}
