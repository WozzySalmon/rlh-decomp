/* boss5a_update 0x10ae68: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since its vectors sit in
 * blocks of their own, state by state, the push is worked out in both arms of its test, and the egg sack is a
 * pointer, and it is built as C++).
 * Per-update behaviour of boss 0x5a, run by creature_update with the boss stage (the stage-1 fight only; other
 * stages return 0). The first update picks the nearest target (boss5a_flag). Returns 0 while the state has
 * CREATURE_STATE_DEAD_MASK (dying; the animation's rate and root scale are set to 1.0). A new stage resets
 * boss_phase, makes the player the creature's target and boss5a_egg_sack the first actor of kind 0x48. Stage 1 takes
 * the flat distance to the player (the VU0 distance, the boss's y set to the player's) and runs the state machine on
 * Creature.boss_phase (the jump table at 0x3f57f0, 13 entries; 2 and 11 do nothing), always returning 1 (verified:
 * disassembly; roles of the states inferred from the clips and messages):  0  runs toward the player at 30
 * (boss_move_toward_target); arrived: state 1, idle.  1  within 3.75: state 9; else turns to the player; turned:
 * clip 152, state 3.  3  within 3.75: state 9; else when the clip is done: state 4.  4  runs at 7; arrived: state 5,
 * clip 42 (rate 1.5), timer 2.  5  within 2.4: asks the player (113); if he is not down and in front (dot of the
 * unit direction with the forward     axis above 0.7071) hits him twice (message 10: damage 2 type 12, then 150 type
 * 0) and sets the hit flag; else     if he is alive pushes him sideways by the armour record's +0x08 along the
 * negated right axis (last_pos kept,     actor_set_body_position, flags2 0x40000). Further away, with flags2
 * 0x20000: turns along the wall normal     (+0x150 / +0x158) or, when it is not within 0.7071 of the forward axis,
 * state 6 (clip 11, timer 3, tells     boss5a_egg_sack message 1). When the distance has grown since the last update
 * the timer runs down; at 0:     state 7, clip 12.  6  the timer runs down; then state 7, clip 12.  7  when the clip
 * is done: state 8, idle.  8  turns to the player; turned: state 0.  9  runs at 3.75 while beyond 4.75 (or running
 * and beyond 3.75); else turns to the player (clip 1 if it was     running) and, turned: clip 75, state 10. 10  on
 * the event frame within 3.75 and in front (dot above 0.866): hits him as in state 5, sets the hit flag; with
 * the flag set and him within 3.75 and (message 113) caught drags him by (forward - right) x 0.7071 x the armour
 * speed; when the clip is done: state 12 (clip 12, timer 3) if the flag is set, else state 0. 12  the timer runs
 * down; at 0 clip 1 and state 0; with the flag set the player within 3.75 is dragged again, or     the flag cleared
 * when he is not caught. */
#define BUILT_AS_CXX
#include "creature_update.h"
#include "actor_kind.h"
#include "path.h"
#include "player.h"
#include "anim.h"

OWN(0x40f560, int boss57_last_stage);
OWN(0x40f570, void *boss5a_egg_sack);
OWN(0x40f5a4, int boss5a_started);
OWN(0x41111c, float boss5a_timer);
OWN(0x411120, int boss5a_hit);
OWN(0x411124, float boss5a_last_distance);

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

static __inline__ void sub_vec3(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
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

static __inline__ void neg_vec3(RwV3d *dst, RwV3d *src)
{
    float x = -src->x;
    float y = -src->y;
    float z = -src->z;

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

static __inline__ void times_vec3(RwV3d *dst, RwV3d *v, float k)
{
    float x = k * v->x;
    float y = k * v->y;
    float z = k * v->z;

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

/* The boss's own data block at actor +0x168, only the word this function reads. */
typedef struct BossData {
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
    AttackRecord *attack;        /* +0x5c (+0x1c4) Creature.attack */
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
    float cooldown;              /* +0xe8 (+0x250) Creature.cooldown */
    Actor *ambush_target;        /* +0xec (+0x254) Creature.ambush_target */
    int phase;                   /* +0xf0 */
} BossData;

#define POSITION(a) ((a)->attach ? actor_target_position((a)->attach) : &(a)->pos)

/* o = the way an actor faces: its forward row, or that of what it is attached to. */
static __inline__ void actor_forward(RwV3d *o, Actor *a)
{
    if (a->attach)
        copy_vec3(o, &((RwMatrix *)path_point_position(a->attach))->at);
    else
        copy_vec3(o, &a->forward);
}

/* o = the direction to the actor's left: its right row (or that of what it is attached to) turned round. */
static __inline__ void actor_left(RwV3d *o, Actor *a)
{
    if (a->attach)
        neg_vec3(o, (RwV3d *)path_point_position(a->attach));
    else
        neg_vec3(o, &a->right);
}

static __inline__ float dot_vec3(RwV3d *a, RwV3d *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

/* Hits the player twice: 2 of type 12, then 150 of type 0. */
#define HIT_TWICE(self) \
    { \
        CreatureHit hit; \
 \
        hit.damage = 2; \
        hit.type = 12; \
        hit.joint = 0; \
        actor_send_message(controlled_actor, self, MSG_HIT, (int)&hit, 0); \
        hit.damage = 150; \
        hit.type = 0; \
        hit.joint = 0; \
        actor_send_message(controlled_actor, self, MSG_HIT, (int)&hit, 0); \
        boss5a_hit = 1; \
    }

/* Moves the player from `from` to `to`. */
static __inline__ void player_move(RwV3d *from, RwV3d *to)
{
    copy_vec3(&controlled_actor->last_pos, from);
    actor_set_body_position(controlled_actor, to);
    controlled_actor->flags2 |= 0x40000;
}

/* Drags the player ahead of the boss and to its left, at the armour record's speed. */
#define PLAYER_DRAG(self, player) \
    { \
        PaddedVec way; \
 \
        { \
            PaddedVec ahead; \
            PaddedVec forward; \
            PaddedVec aside; \
            PaddedVec left; \
 \
            actor_forward(&forward.v, self); \
            scale_vec3(&ahead.v, &forward.v, 0.707f); \
            actor_left(&left.v, self); \
            scale_vec3(&aside.v, &left.v, 0.707f); \
            sub_vec3(&way.v, &ahead.v, &aside.v); \
        } \
        { \
            PaddedVec spot; \
            PaddedVec push; \
 \
            times_vec3(&push.v, &way.v, ACTOR_ARMOR(self)->run_speed); \
            add_vec3(&spot.v, player, &push.v); \
            player_move(player, &spot.v); \
        } \
    }

int boss5a_update(Creature *creature, int stage)
{
    Actor *self = (Actor *)creature;
    BossData *data = (BossData *)ACTOR_DATA(creature);
    PaddedVec own;
    PaddedVec player;
    float distance;

    if (!boss5a_flag) {
        boss_pick_nearest_target(creature);
        boss5a_flag = 1;
    }
    if (creature->state & CREATURE_STATE_DEAD_MASK) {
        creature->anim->rate = 1.0f;
        creature->anim->root_scale = 1.0f;
        return 0;
    }
    if (boss57_last_stage != stage) {
        boss5a_egg_sack = kind_lists[KIND_EGG_SACK].first;
        creature->target = controlled_actor;
        data->phase = 0;
    }
    boss57_last_stage = stage;
    if (stage != 1)
        return 0;
    copy_vec3(&own.v, POSITION(self));
    copy_vec3(&player.v, POSITION(controlled_actor));
    own.v.y = player.v.y;
    distance = point_distance(&own.v, &player.v);
    if (!boss5a_started) {
        boss5a_last_distance = distance;
        boss5a_started = 1;
    }
    switch (data->phase) {
    case 0:
        if (boss_move_toward_target(creature, 1, 1, 0, 30.0f, 0)) {
            data->phase = 1;
            actor_start_idle(self);
        }
        break;
    case 1:
        if (distance < 3.75f) {
            data->phase = 9;
        } else if (actor_turn_toward_point(self, &player.v, 0)) {
            data->phase = 3;
            actor_start_clip(self, 152, 18);
        }
        break;
    case 3:
        if (distance < 3.75f)
            data->phase = 9;
        else if (actor_clip_done(self))
            data->phase = 4;
        else
            actor_turn_toward_point(self, &player.v, 0);
        break;
    case 4:
        if (boss_move_toward_target(creature, 1, 1, 1, 7.0f, 0)) {
            data->phase = 5;
            if (creature->anim->clip != 42)
                actor_start_clip(self, 42, 17);
            creature->anim->rate = 1.5f;
            boss5a_timer = 2.0f;
            boss5a_hit = 0;
        }
        break;
    case 5:
        if (distance < 2.4f) {
            PaddedVec way;
            int down;

            actor_send_message(controlled_actor, self, MSG_IS_DOWN, (int)&down, 0);
            way.v.x = (player.v.x - own.v.x) / distance;
            way.v.y = (player.v.y - own.v.y) / distance;
            way.v.z = (player.v.z - own.v.z) / distance;
            if (!down) {
                PaddedVec ahead;

                actor_forward(&ahead.v, self);
                if (dot_vec3(&ahead.v, &way.v) > 0.707f)
                    HIT_TWICE(self)
            } else if (ACTOR_HEALTH(controlled_actor) > 0) {
                PaddedVec left;
                PaddedVec place;

                actor_left(&left.v, self);
                copy_vec3(&place.v, &player.v);
                if (dot_vec3(&left.v, &way.v) < 0.0f) {
                    PaddedVec push;

                    times_vec3(&push.v, &left.v, -creature->armor->run_speed);
                    copy_vec3(&way.v, &push.v);
                } else {
                    PaddedVec push;

                    times_vec3(&push.v, &left.v, creature->armor->run_speed);
                    copy_vec3(&way.v, &push.v);
                }
                add_vec3(&place.v, &place.v, &way.v);
                copy_vec3(&controlled_actor->last_pos, &player.v);
                actor_set_body_position(controlled_actor, &place.v);
                controlled_actor->flags2 |= 0x40000;
            }
            if (boss5a_timer < 0.13333334f)
                boss5a_timer = 0.13333334f;
        } else if (creature->flags2 & 0x20000) {
            PaddedVec way;
            PaddedVec ahead;
            float side;

            set_vec3(&way.v, -ACTOR_FIELD(creature, float, 344), 0.0f, ACTOR_FIELD(creature, float, 336));
            actor_forward(&ahead.v, self);
            vec3_normalize_inline(&way.v);
            side = dot_vec3(&way.v, &ahead.v);
            if (__builtin_fabsf(side) > 0.707f) {
                if (side < 0.0f) {
                    PaddedVec back;

                    neg_vec3(&back.v, &way.v);
                    copy_vec3(&way.v, &back.v);
                }
                {
                    PaddedVec spot;

                    add_vec3(&spot.v, POSITION(self), &way.v);
                    actor_turn_toward_point(self, &spot.v, 0);
                }
            } else {
                actor_start_clip(self, 11, 18);
                boss5a_timer = 3.0f;
                creature->anim->rate = 1.0f;
                data->phase = 6;
                if (boss5a_egg_sack)
                    actor_send_message((Actor *)boss5a_egg_sack, self, MSG_START, 0, 0);
            }
        }
        if (boss5a_last_distance < distance) {
            boss5a_timer -= 0.033333335f;
            if (boss5a_timer <= 0.0f) {
                creature->anim->rate = 1.0f;
                data->phase = 7;
                actor_start_clip(self, 12, 18);
            }
        }
        break;
    case 6:
        boss5a_timer -= 0.033333335f;
        if (boss5a_timer <= 0.0f) {
            data->phase = 7;
            actor_start_clip(self, 12, 18);
        }
        break;
    case 7:
        if (actor_clip_done(self)) {
            data->phase = 8;
            actor_start_idle(self);
        }
        break;
    case 8:
        if (actor_turn_toward_point(self, &player.v, 0))
            data->phase = 0;
        break;
    case 9:
        if (distance > 4.75f || (creature->anim->clip == 42 && distance > 3.75f)) {
            boss_move_toward_target(creature, 1, 1, 1, 3.75f, 0);
        } else {
            if (creature->anim->clip == 42)
                actor_start_clip(self, 1, 17);
            if (actor_turn_toward_point(self, &player.v, 0)) {
                actor_start_clip(self, 75, 18);
                data->phase = 10;
                boss5a_hit = 0;
            }
        }
        break;
    case 10:
        if (actor_clip_on_event_frame(self)) {
            int down;

            actor_send_message(controlled_actor, self, MSG_IS_DOWN, (int)&down, 0);
            if (distance <= 3.75f && !down) {
                PaddedVec way;
                PaddedVec ahead;

                way.v.x = (player.v.x - own.v.x) / distance;
            way.v.y = (player.v.y - own.v.y) / distance;
            way.v.z = (player.v.z - own.v.z) / distance;
                actor_forward(&ahead.v, self);
                if (dot_vec3(&ahead.v, &way.v) > 0.866f)
                    HIT_TWICE(self)
            }
        } else if (boss5a_hit && distance < 3.75f) {
            int down;

            actor_send_message(controlled_actor, self, MSG_IS_DOWN, (int)&down, 0);
            if (down)
                PLAYER_DRAG(self, &player.v);
        }
        if (actor_clip_done(self)) {
            if (boss5a_hit) {
                data->phase = 12;
                actor_start_clip(self, 12, 17);
                boss5a_timer = 3.0f;
            } else {
                data->phase = 0;
            }
        }
        break;
    case 12:
        boss5a_timer -= 0.033333335f;
        if (boss5a_timer <= 0.0f) {
            actor_start_clip(self, 1, 17);
            data->phase = 0;
        }
        if (boss5a_hit && distance < 3.75f) {
            int down;

            actor_send_message(controlled_actor, self, MSG_IS_DOWN, (int)&down, 0);
            if (down)
                PLAYER_DRAG(self, &player.v)
            else
                boss5a_hit = 0;
        }
        break;
    }
    boss5a_last_distance = distance;
    return 1;
}
