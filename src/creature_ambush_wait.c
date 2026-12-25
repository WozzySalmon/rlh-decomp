/* creature_ambush_wait 0x11a848: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since its frame is
 * scoped 16-byte vectors with inline helpers, and it is built as C++).
 * A creature lying in ambush (CREATURE_STATE_AMBUSH_COVER and CREATURE_STATE_AMBUSH_BEHIND; others turn to their
 * move target and idle). It sets the player as its target and asks for the centre point (message 126) of itself (A)
 * and of the target (B), moves A half the creature's radius along its heading and sees whether B is in sight: nearer
 * than the creature's sight range (near_range), no world wall between (collision_line_hits_world) and no actor
 * blocking (actor_segment_clear). Seen, or nearer than the ambush point's sight range, it attacks
 * (creature_attack_target) unless in CREATURE_STATE_AMBUSH_BEHIND, which attacks only when the player faces roughly
 * along the line (dot of the unit direction A to B with the player's forward above 0.707). In
 * CREATURE_STATE_AMBUSH_COVER with its timer (Creature.cooldown) run out and no wall between its move target and B
 * within range and flags2 bit 0x100 clear, it rises to CREATURE_STATE_COVER_SHOOT (phase 0); otherwise it turns
 * towards the point one unit from A in the direction perpendicular to A's move target, on the side the player is on,
 * and idles when turned. */
#define BUILT_AS_CXX
#include "creature_update.h"
#include "collision.h"
#include "world.h"
#include "path.h"
#include "camera_actor.h"
#include "system.h"
#include "maths.h"

/* A vector as the original keeps one: 16 bytes, the last word unused (inferred: the frame's slots, the actor's fields). */
typedef struct { RwV3d v; float unused; } __attribute__((aligned(16))) PaddedVec;

/* The creature's data block at actor +0x168, only the words this function reads. */
typedef struct WaitData {
    int template_model;          /* +0x00 (+0x168) Creature.template_model */
    int section;                 /* +0x04 (+0x16c) Creature.section */
    unsigned int life_flags;     /* +0x08 (+0x170) Creature.life_flags */
    int template_type;           /* +0x0c (+0x174) Creature.template_type */
    int spawner;                 /* +0x10 (+0x178) Creature.spawner */
    int start_health;            /* +0x14 (+0x17c) Creature.spawn_health */
    unsigned int max_health;     /* +0x18 (+0x180) Creature.max_health */
    int armor_value;             /* +0x1c (+0x184) Creature.armor_value */
    char unknown_20[0x04];       /* +0x20 not read here */
    int route_index;             /* +0x24 (+0x18c) Creature.route_index */
    int weapon_decl;             /* +0x28 (+0x190) Creature.weapon_decl */
    unsigned int sight;          /* +0x2c (+0x194) how far it sees */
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
    float wait;                  /* +0xe8 (+0x250) seconds left to wait */
    Actor *ambush_target;        /* +0xec (+0x254) the ambush point */
    int phase;                   /* +0xf0 (+0x258) */
} WaitData;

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
    dst->x = k * v->x;
    dst->y = k * v->y;
    dst->z = k * v->z;
}

/* v = -v, worked out in a vector of its own. */
static __inline__ void turn_back(RwV3d *v)
{
    RwV3d r;

    neg_vec3(&r, v);
    copy_vec3(v, &r);
}

/* o = a + b, worked out in a vector of its own. */
static __inline__ void set_add(RwV3d *o, RwV3d *a, RwV3d *b)
{
    RwV3d r;

    add_vec3(&r, a, b);
    copy_vec3(o, &r);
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

void creature_ambush_wait(Creature *creature)
{
    Actor *self = (Actor *)creature;
    WaitData *data = (WaitData *)ACTOR_DATA(creature);
    AmbushPointData *point;
    PaddedVec a;
    PaddedVec b;
    float distance;
    float offset;
    int seen;

    creature->target = controlled_actor;
    actor_send_message(self, self, MSG_AIM_POINT, (int)&a, 0);
    actor_send_message(creature->target, self, MSG_AIM_POINT, (int)&b, 0);
    distance = point_distance(&a.v, &b.v);
    point = AMBUSH_POINT_DATA(data->ambush_target);
    offset = self->bounding_radius * 0.5f;
    {
        PaddedVec d;
        PaddedVec f;

        if (self->attach)
            copy_vec3(&f.v, &((RwMatrix *)path_point_position(self->attach))->at);
        else
            copy_vec3(&f.v, &self->forward);
        scale_vec3(&d.v, &f.v, offset);
        add_vec3(&a.v, &a.v, &d.v);
    }
    seen = 0;
    if (distance < (float)data->sight) {
        if (!collision_line_hits_world(world_sections[WORLD_BASE].world, &a.v, &b.v))
            seen = !actor_segment_clear(self, &a.v, &b.v, 0, 0, 0);
    }
    if (seen || distance < point->sight_range) {
        if (creature->state != CREATURE_STATE_AMBUSH_BEHIND) {
            creature_attack_target(creature, controlled_actor);
        } else {
            PaddedVec dir;

            sub_vec3(&dir.v, &b.v, &a.v);
            vec3_normalize_inline(&dir.v);
            {
                PaddedVec fx;
                PaddedVec fy;
                PaddedVec fz;
                float dot;

                if (controlled_actor->attach)
                    copy_vec3(&fx.v, &((RwMatrix *)path_point_position(controlled_actor->attach))->at);
                else
                    copy_vec3(&fx.v, &controlled_actor->forward);
                dot = dir.v.x * fx.v.x;
                if (controlled_actor->attach)
                    copy_vec3(&fy.v, &((RwMatrix *)path_point_position(controlled_actor->attach))->at);
                else
                    copy_vec3(&fy.v, &controlled_actor->forward);
                dot += dir.v.y * fy.v.y;
                if (controlled_actor->attach)
                    copy_vec3(&fz.v, &((RwMatrix *)path_point_position(controlled_actor->attach))->at);
                else
                    copy_vec3(&fz.v, &controlled_actor->forward);
                dot += dir.v.z * fz.v.z;
                if ((double)dot > 0.707)
                    creature_attack_target(creature, controlled_actor);
            }
        }
    }
    if (creature->state == CREATURE_STATE_AMBUSH_COVER) {
        if (data->wait <= 0.0f) {
            PaddedVec from;

            copy_vec3(&from.v, &creature->move_target);
            from.v.y = a.v.y;
            if (!collision_line_hits_world(world_sections[WORLD_BASE].world, &from.v, &b.v)
                && distance < (float)data->sight && !(creature->flags2 & 0x100)) {
                creature->state = CREATURE_STATE_COVER_SHOOT;
                data->phase = 0;
            }
        }
    }
    if (creature->state == CREATURE_STATE_AMBUSH_COVER) {
        PaddedVec dir;

        sub_vec3(&dir.v, &b.v, &a.v);
        vec3_normalize_inline(&dir.v);
        {
            PaddedVec line;
            PaddedVec side;
            PaddedVec spot;

            sub_vec3(&line.v, &creature->move_target, &a.v);
            set_vec3(&side.v, -line.v.z, 0.0f, line.v.x);
            vec3_normalize_inline(&side.v);
            if (dir.v.x * side.v.x + dir.v.y * side.v.y + dir.v.z * side.v.z < 0.0f)
                turn_back(&side.v);
            set_add(&spot.v, &a.v, &side.v);
            if (actor_turn_toward_point(self, &spot.v, 0))
                actor_start_idle(self);
        }
    } else if (actor_turn_toward_point(self, &creature->move_target, 0)) {
        actor_start_idle(self);
    }
}
