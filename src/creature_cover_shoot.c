/* creature_cover_shoot 0x11af28: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since its frame is
 * scoped 16-byte vectors with inline helpers, and the side step's test takes the actor's left three times, once for
 * each part, and it is built as C++).
 * Update of a creature shooting from its ambush point. Within 2 units of the target it attacks at once. Otherwise,
 * by boss_phase (verified from the disassembly, roles inferred): 0 walk to its move target (side-step clip 230 /
 * 231), 1 wait for the clip, 2 turn toward the target when the line is blocked-free and pick the attack (clip 112
 * when the segment meets a type 7 actor), 3 play the attack and fire on its two frames, 4 within 5 units go back to
 * CREATURE_STATE_ATTACK, else pick a point beside the ambush point, 5 turn to it and walk to the ambush point, 6
 * wait, pause a random time and idle (CREATURE_STATE_AMBUSH_COVER). Dead at health < 2 outside phases 1 and 6. */
#define BUILT_AS_CXX
#include "creature_update.h"
#include "actor_kind.h"
#include "collision.h"
#include "world.h"
#include "rand.h"
#include "maths.h"
#include "camera_actor.h"

/* A vector as the original keeps one: 16 bytes, the last word unused (inferred: the frame's slots, the actor's fields). */
typedef struct { RwV3d v; float unused; } __attribute__((aligned(16))) PaddedVec;

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void set_vec3(RwV3d *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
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

/* The creature's data block at actor +0x168, only the words this function reads. */
typedef struct CoverData {
    int template_model;          /* +0x00 (+0x168) Creature.template_model */
    int section;                 /* +0x04 (+0x16c) Creature.section */
    unsigned int life_flags;     /* +0x08 (+0x170) Creature.life_flags */
    int template_type;           /* +0x0c (+0x174) Creature.template_type */
    int spawner;                 /* +0x10 (+0x178) Creature.spawner */
    int start_health;            /* +0x14 (+0x17c) Creature.spawn_health */
    unsigned int max_health;     /* +0x18 (+0x180) Creature.max_health */
    int armor_value;             /* +0x1c (+0x184) Creature.armor_value */
    float sight;                 /* +0x20 (+0x188) Creature.view_angle */
    int route_index;             /* +0x24 (+0x18c) Creature.route_index */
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
    Actor *post;                 /* +0xec (+0x254) the ambush point */
    int phase;                   /* +0xf0 (+0x258) */
} CoverData;

/* o = the direction to the actor's left: its right row (or that of what it is attached to) turned round. */
static __inline__ void actor_left(RwV3d *o, Actor *a)
{
    if (a->attach)
        neg_vec3(o, (RwV3d *)path_point_position(a->attach));
    else
        neg_vec3(o, &a->right);
}

/* Starts the side-step clip (230 left, 231 right) toward `to`, scaled to the distance. */
static __inline__ void side_step_to(Creature *creature, CoverData *data, RwV3d *from, RwV3d *to, int next_phase)
{
    PaddedVec d;
    float distance;
    float side;
    float length;
    int clip;

    sub_vec3(&d.v, to, from);
    distance = vec3_length_inline(&d.v);
    {
        PaddedVec a;
        PaddedVec b;
        PaddedVec c;

        actor_left(&a.v, (Actor *)creature);
        side = d.v.x * a.v.x;
        actor_left(&b.v, (Actor *)creature);
        side += d.v.y * b.v.y;
        actor_left(&c.v, (Actor *)creature);
        clip = 230;
        if (0.0f < side + d.v.z * c.v.z)
            clip = 231;
    }
    length = creature_clip_travel_length(creature->anim, clip);
    data->phase = next_phase;
    creature->anim->root_scale = distance / (creature->model_scale * length);
    actor_start_clip((Actor *)creature, clip, 0x12);
}

void creature_cover_shoot(Creature *creature)
{
    Actor *self = (Actor *)creature;
    CoverData *data = (CoverData *)ACTOR_DATA(creature);
    Actor *target = creature->target;
    AmbushPointData *post;
    PaddedVec me;
    PaddedVec aim;
    PaddedVec goal;
    PaddedVec home;

    actor_send_message(self, self, MSG_AIM_POINT, (int)&me, 0);
    actor_send_message(target, self, MSG_AIM_POINT, (int)&aim, 0);
    copy_vec3(&goal.v, &creature->move_target);
    post = AMBUSH_POINT_DATA(data->post);
    copy_vec3(&home.v, data->post->attach ? actor_target_position(data->post->attach) : &data->post->pos);
    if (point_distance(&me.v, &aim.v) < 2.0f)
        creature_attack_target(creature, creature->target);
    switch (data->phase) {
    case 0:
        side_step_to(creature, data, &me.v, &goal.v, 1);
        break;
    case 1:
        if (actor_clip_done(self)) {
            PaddedVec d;

            data->phase = 2;
            creature->anim->root_scale = 1.0f;
            sub_vec3(&d.v, &goal.v, &me.v);
        }
        break;
    case 2:
        if (collision_line_hits_world(world_sections[WORLD_BASE].world, &me.v, &aim.v)) {
            data->attack = 0;
            data->phase = 4;
        } else if (actor_turn_toward_point(self, &aim.v, 0)) {
            PaddedVec hit;
            Actor *blocker;

            data->phase = 3;
            blocker = actor_segment_query(self, &me.v, &aim.v, &hit.v, 8, 1.0f);
            if (blocker && blocker->kind == KIND_CREATURE) {
                actor_start_clip(self, 0x70, 0x12);
                data->phase = 4;
            } else {
                data->attack = creature_attack_by_index(creature->type, creature_gun_alt_attacks, creature->anim->group, 0);
                actor_start_clip(self, data->attack->clip, 0x12);
            }
        }
        break;
    case 3: {
        unsigned int frame = actor_clip_frame(self);
        int frames = ((int *)data->attack)[1];
        unsigned int first = frames & 0xff;
        unsigned int second = (frames >> 8) & 0xff;

        if (frame == first || frame == second)
            creature_fire(creature, frame == first, frame == second);
        else if (actor_clip_done(self))
            data->phase = 4;
        else
            actor_turn_toward_point(self, &aim.v, 0);
        break;
    }
    case 4:
        if (!data->attack || actor_clip_done(self)) {
            if (point_distance(&me.v, &aim.v) < 5.0f) {
                data->phase = 0;
                creature->state = CREATURE_STATE_ATTACK;
            } else {
                PaddedVec forward;

                data->phase = 5;
                sub_vec3(&forward.v, &aim.v, &me.v);
                vec3_normalize_inline(&forward.v);
                {
                    PaddedVec away;
                    PaddedVec side;
                    PaddedVec to;

                    sub_vec3(&away.v, &home.v, &me.v);
                    set_vec3(&side.v, -away.v.z, 0.0f, away.v.x);
                    vec3_normalize_inline(&side.v);
                    if (forward.v.x * side.v.x + forward.v.y * side.v.y + forward.v.z * side.v.z < 0.0f) {
                        PaddedVec back;

                        neg_vec3(&back.v, &side.v);
                        copy_vec3(&side.v, &back.v);
                    }
                    {
                        PaddedVec sum;

                        add_vec3(&sum.v, &me.v, &side.v);
                        copy_vec3(&to.v, &sum.v);
                    }
                    copy_vec3(&creature->move_target, &to.v);
                }
            }
        }
        break;
    case 5:
        if (actor_turn_toward_point(self, &creature->move_target, 0)) {
            side_step_to(creature, data, &me.v, &home.v, 6);
            if (post->spot)
                copy_vec3(&creature->move_target, post->spot);
        }
        break;
    case 6:
        if (actor_clip_done(self)) {
            data->wait = rand_float_range(post->wait_min, post->wait_max);
            if (data->wait < 0.5f)
                data->wait = 0.5f;
            data->phase = 0;
            creature->anim->root_scale = 1.0f;
            creature->state = CREATURE_STATE_AMBUSH_COVER;
        }
        break;
    }
    if (creature->health < 2 && data->phase != 1 && data->phase != 6)
        creature_enter_dead_state(creature);
}
