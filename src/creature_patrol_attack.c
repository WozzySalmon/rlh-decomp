/* creature_patrol_attack 0x11b9c8: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since its frame
 * is scoped 16-byte vectors with inline helpers, and the parts of the path along the creature's axes take the axis
 * three times each, and it is built as C++).
 * Update of a patrolling creature that has seen the player (the target is the controlled actor). Counts its two
 * timers (+0x250, +0x260) down; outside phases 0, 5 and 6, closer than 5 units it attacks at once. By boss_phase
 * (verified from the disassembly, roles inferred): 0 pick the path node route_index and route to it, 5 follow the
 * route, 6 walk to the node, 7 choose the next node from the graph, 1 wait for a clear line (or turn to the player),
 * 9 run the node's arrival actions, 2 walk to the move target turning and choosing the walk clip by the direction, 4
 * shoot with the event frame, 8 turn and pick an attack, 3 play the attack and fire on its two frames. Phase 7 / 2 /
 * 4 end by a random 2 to 5 s timer. */
#define BUILT_AS_CXX
#include "creature_update.h"
#include "collision.h"
#include "path.h"
#include "script.h"
#include "rand.h"
#include "maths.h"
#include "camera_actor.h"
#include "system.h"

#define TICK 0.033333335f

/* A vector as the original keeps one: 16 bytes, the last word unused (inferred: the frame's slots, the actor's fields). */
typedef struct { RwV3d v; float unused; } __attribute__((aligned(16))) PaddedVec;

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void sub_vec3(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ void neg_vec3(RwV3d *dst, RwV3d *src)
{
    float x = -src->x;
    float y = -src->y;
    float z = -src->z;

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

/* o = the direction to the actor's left: its right row (or that of what it is attached to) turned round. */
static __inline__ void actor_left(RwV3d *o, Actor *a)
{
    if (a->attach)
        neg_vec3(o, (RwV3d *)path_point_position(a->attach));
    else
        neg_vec3(o, &a->right);
}

/* o = the forward axis of the actor's matrix, or of what it is attached to. */
static __inline__ void actor_forward(RwV3d *o, Actor *a)
{
    if (a->attach)
        copy_vec3(o, &((RwMatrix *)path_point_position(a->attach))->at);
    else
        copy_vec3(o, &a->forward);
}

/* The creature's data block at actor +0x168, only the words this function reads. */
typedef struct PatrolData {
    int template_model;          /* +0x00 (+0x168) Creature.template_model */
    int section;                 /* +0x04 (+0x16c) Creature.section */
    unsigned int life_flags;     /* +0x08 (+0x170) Creature.life_flags */
    int template_type;           /* +0x0c (+0x174) Creature.template_type */
    int spawner;                 /* +0x10 (+0x178) Creature.spawner */
    int start_health;            /* +0x14 (+0x17c) Creature.spawn_health */
    unsigned int max_health;     /* +0x18 (+0x180) Creature.max_health */
    int armor_value;             /* +0x1c (+0x184) Creature.armor_value */
    float sight;                 /* +0x20 (+0x188) Creature.view_angle */
    int first_node;              /* +0x24 (+0x18c) */
    int weapon_decl;             /* +0x28 (+0x190) Creature.weapon_decl */
    unsigned int near_range;     /* +0x2c (+0x194) Creature.near_range */
    unsigned int far_range;      /* +0x30 (+0x198) Creature.far_range */
    unsigned int spray_colour;   /* +0x34 (+0x19c) Creature.spray_colour */
    int shadow_type;             /* +0x38 (+0x1a0) Creature.shadow_type */
    float mass;                  /* +0x3c (+0x1a4) Creature.mass */
    int death_effect;            /* +0x40 (+0x1a8) Creature.death_effect */
    int burst_effect;            /* +0x44 (+0x1ac) Creature.burst_effect */
    int swap_model;              /* +0x48 (+0x1b0) Creature.swap_model */
    void *actions;               /* +0x4c (+0x1b4) Creature.actions */
    int actions_count;           /* +0x50 (+0x1b8) Creature.actions_count */
    int actions_cursor;          /* +0x54 (+0x1bc) Creature.actions_cursor */
    int actions_mask;            /* +0x58 (+0x1c0) Creature.actions_mask */
    AttackRecord *attack;        /* +0x5c (+0x1c4) */
    char unknown_60[0x04];       /* +0x60 not read here */
    float stun_buildup;          /* +0x64 (+0x1cc) Creature.stun_buildup */
    float move_range;            /* +0x68 (+0x1d0) Creature.move_range */
    int weapon_type;             /* +0x6c (+0x1d4) Creature.weapon_type */
    Actor *watched;              /* +0x70 (+0x1d8) Creature.watched */
    Actor *weapon;               /* +0x74 (+0x1dc) Creature.weapon */
    Actor *listener;             /* +0x78 (+0x1e0) Creature.listener */
    Actor *held_item;            /* +0x7c (+0x1e4) Creature.held_item */
    float trigger_wait;          /* +0x80 (+0x1e8) Creature.trigger_wait */
    int hold_trigger;            /* +0x84 (+0x1ec) Creature.hold_trigger */
    int hold_flags;              /* +0x88 (+0x1f0) Creature.hold_flags */
    int route_mode;              /* +0x8c (+0x1f4) Creature.route_mode */
    int last_hit_type;           /* +0x90 (+0x1f8) Creature.last_hit_type */
    char unknown_94[0x08];       /* +0x94 not read here */
    int voice_handle;            /* +0x9c (+0x204) Creature.voice_handle */
    int enable_flag;             /* +0xa0 (+0x208) Creature.enable_flag */
    float gun_damage_scale;      /* +0xa4 (+0x20c) Creature.gun_damage_scale */
    int voice_line_0;            /* +0xa8 (+0x210) Creature.voice_line_0 */
    int voice_line_1;            /* +0xac (+0x214) Creature.voice_line_1 */
    int voice_line_2;            /* +0xb0 (+0x218) Creature.voice_line_2 */
    int regen_percent;           /* +0xb4 (+0x21c) Creature.regen_percent */
    int regen_amount;            /* +0xb8 (+0x220) Creature.regen_amount */
    int down_duration;           /* +0xbc (+0x224) Creature.down_duration */
    int down_hit_duration;       /* +0xc0 (+0x228) Creature.down_hit_duration */
    int always_update;           /* +0xc4 (+0x22c) Creature.always_update */
    int formation_index;         /* +0xc8 (+0x230) Creature.formation_index */
    int gibbed;                  /* +0xcc (+0x234) Creature.gibbed */
    unsigned int ai_flags;       /* +0xd0 (+0x238) Creature.ai_flags */
    int partner;                 /* +0xd4 (+0x23c) Creature.state_data */
    int knockdown_health;        /* +0xd8 (+0x240) Creature.knockdown_health */
    float down_timer;            /* +0xdc (+0x244) Creature.down_timer */
    float state_timer;           /* +0xe0 (+0x248) Creature.state_timer */
    AiRecord *ai;                /* +0xe4 (+0x24c) Creature.ai */
    float wait;                  /* +0xe8 (+0x250) */
    Actor *ambush_target;        /* +0xec (+0x254) Creature.ambush_target; not read here (verified layout) */
    int phase;                   /* +0xf0 (+0x258) */
    float lost_sight_timer;      /* +0xf4 (+0x25c) Creature.lost_sight_timer; not read here (verified layout) */
    float pause;                 /* +0xf8 (+0x260) */
} PatrolData;

static __inline__ void div_vec3(RwV3d *dst, RwV3d *v, float k)
{
    float x = v->x / k;
    float y = v->y / k;
    float z = v->z / k;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

/* How much of d lies along the actor's left, and along its forward. */
#define ALONG(axis, out, d) \
    { \
        PaddedVec a; \
        PaddedVec b; \
        PaddedVec c; \
 \
        axis(&a.v, self); \
        out = a.v.x * (d).x; \
        axis(&b.v, self); \
        out += b.v.y * (d).y; \
        axis(&c.v, self); \
        out += c.v.z * (d).z; \
    }

/* The same, the running sum apart from the answer (the original's registers differ this way; inferred). */
#define ALONG_SUM(axis, out, d) \
    { \
        PaddedVec a; \
        PaddedVec b; \
        PaddedVec c; \
        float sum; \
 \
        axis(&a.v, self); \
        sum = a.v.x * (d).x; \
        axis(&b.v, self); \
        sum += b.v.y * (d).y; \
        axis(&c.v, self); \
        out = sum + c.v.z * (d).z; \
    }

void creature_patrol_attack(Creature *creature)
{
    Actor *self = (Actor *)creature;
    PatrolData *data = (PatrolData *)ACTOR_DATA(creature);
    PaddedVec me;
    PaddedVec aim;
    PaddedVec goal;

    actor_send_message(self, self, MSG_AIM_POINT, (int)&me, 0);
    actor_send_message(controlled_actor, self, MSG_AIM_POINT, (int)&aim, 0);
    copy_vec3(&goal.v, &creature->move_target);
    data->pause -= TICK;
    data->wait -= TICK;
    if (data->phase != 0 && data->phase != 5 && data->phase != 6) {
        PaddedVec d;
        float distance;
        float ahead;

        sub_vec3(&d.v, &me.v, &aim.v);
        distance = vec3_length_inline(&d.v);
        div_vec3(&d.v, &d.v, distance);
        ALONG_SUM(actor_forward, ahead, d.v)
        if (distance < 5.0f) {
            creature_attack_target(creature, controlled_actor);
            return;
        }
    }
    switch (data->phase) {
    case 0: {
        PathNode *node;

        if (data->first_node >= 0 && (node = path_node_by_index(data->first_node)) != 0) {
            creature->route_goal = (RwV3d *)node;
            copy_vec3(&creature->move_target, &node->pos);
            creature->move_target.y = me.v.y;
            if (collision_line_clear(&me.v, &creature->move_target)) {
                data->phase = 6;
            } else if (actor_follow_route_to_point(self, &creature->move_target)) {
                data->phase = 5;
            } else {
                creature->state = CREATURE_STATE_IDLE;
                break;
            }
            creature->target = controlled_actor;
        } else {
            creature->state = CREATURE_STATE_IDLE;
        }
        break;
    }
    case 5:
        if (!actor_follow_route_to_point(self, &creature->move_target))
            data->phase = 6;
        break;
    case 6:
        if (actor_turn_toward_point(self, &creature->move_target, 0)
            && path_step_run(self, (PathNode *)&creature->move_target, 1.0f)) {
            data->wait = rand_float_range(2.0f, 5.0f);
            data->pause = rand_float_range(2.0f, 5.0f);
            data->phase = 7;
            creature->route_prev = 0;
        }
        break;
    case 7: {
        PathNode *prev = (PathNode *)creature->route_prev;
        PathNode *node;

        creature->route_prev = creature->route_goal;
        node = path_choose_successor(self, (PathNode *)creature->route_goal, prev, creature->route_flags, 0.0f);
        if (!node) {
            creature->state = CREATURE_STATE_IDLE;
        } else {
            data->phase = 1;
            creature->route_node = node;
            creature->route_goal = (RwV3d *)node;
            copy_vec3(&creature->move_target, &node->pos);
            creature->move_target.y = me.v.y;
        }
        break;
    }
    case 1:
        if (collision_line_clear(&me.v, &aim.v)) {
            if (data->pause < 1.0f) {
                if (data->pause <= 0.0f)
                    data->phase = 8;
                else
                    data->wait = data->pause + TICK;
            } else {
                data->phase = 9;
            }
        } else if (data->wait <= 0.0f) {
            data->phase = 9;
        } else if (actor_turn_toward_point(self, &aim.v, 0)) {
            actor_start_idle(self);
        }
        break;
    case 9:
        script_run_actions(self, ((PathNode *)creature->route_goal)->actions, ((PathNode *)creature->route_goal)->action_count, 8, 0);
        data->phase = 2;
        /* fall into phase 2 */
    case 2: {
        float distance = point_distance(&me.v, &creature->move_target);

        if (distance < 1.0f) {
            data->phase = 7;
            script_run_actions(self, ((PathNode *)creature->route_goal)->actions, ((PathNode *)creature->route_goal)->action_count, 1, 0);
        } else if (data->pause <= 0.0f && collision_line_clear(&me.v, &aim.v)
                   && (unsigned int)(creature->anim->clip - 200) < 2 && 0.8f < distance) {
            data->phase = 4;
        } else {
            PaddedVec d;
            float side;
            float ahead;
            int cur;
            int want;

            actor_turn_at_rate(self, &aim.v, 0, creature->armor->turn_rate);
            sub_vec3(&d.v, &creature->move_target, &me.v);
            vec3_normalize_inline(&d.v);
            ALONG(actor_left, side, d.v)
            ALONG_SUM(actor_forward, ahead, d.v)
            cur = creature->anim->clip;
            if (0.707f < side)
                want = 200;
            else if (side < -0.707f)
                want = 201;
            else
                want = 0.0f < ahead ? 41 : 43;
            copy_vec3(&self->velocity, &d.v);
            creature->flags2 |= 0x400000;
            if (cur != want
                && (!((unsigned int)(cur - 200) < 2 || cur == 41 || cur == 43) || (double)side > 0.766
                    || ((double)side < 0.643 && (double)side > -0.643) || (double)side < -0.766))
                actor_start_clip(self, want, 0x11);
        }
        break;
    }
    case 4: {
        PaddedVec d;
        float side;

        sub_vec3(&d.v, &creature->move_target, &me.v);
        ALONG(actor_left, side, d.v)
        actor_turn_toward_point(self, &aim.v, 0);
        if (creature->anim->clip == 201)
            actor_start_clip(self, 203, 0x12);
        else if (creature->anim->clip == 200)
            actor_start_clip(self, 202, 0x12);
        if (actor_clip_on_event_frame(self)) {
            creature_fire(creature, 1, 1);
        } else if (actor_clip_done(self)) {
            data->phase = 2;
            data->pause = rand_float_range(2.0f, 5.0f);
        }
        break;
    }
    case 8:
        if (actor_turn_toward_point(self, &aim.v, 0)) {
            data->attack = creature_attack_by_index(creature->type, creature_gun_alt_attacks, creature->anim->group, 0);
            actor_start_clip(self, data->attack->clip, 0x12);
            data->phase = 3;
        }
        break;
    case 3: {
        unsigned int frame = actor_clip_frame(self);
        int frames = ((int *)data->attack)[1];
        unsigned int first = frames & 0xff;
        unsigned int second = (frames >> 8) & 0xff;

        if (frame == first || frame == second) {
            creature_fire(creature, frame == first, frame == second);
        } else if (actor_clip_done(self)) {
            data->phase = 7;
            data->pause = rand_float_range(2.0f, 5.0f);
        } else {
            actor_turn_toward_point(self, &aim.v, 0);
        }
        break;
    }
    }
}
