/* creature_death_blast 0x11f028: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since its frame is
 * scoped 16-byte vectors, its colours and vectors go to explosion_spawn as copies made at the call, and it is built
 * as C++).
 * A creature of a blast type dies in an explosion (verified from the disassembly; roles inferred). With an effect id
 * in burst_effect it starts that effect, else spawns an explosion at its centre (types 41, 56, 57: big, sound 294-296;
 * types 35, 28: small, 0.5 below the body, sound 297-299). Sets actor flag 0x80, then sends message 10 (a hit of
 * type 4) to every actor of filter 0xa7 in the radius with a clear line: full damage within the inner radius, less
 * beyond it, none past the radius. Health goes to 0. A type listed in none of those leaves the radii and the damage
 * as the caller's registers had them (open: the original reads f20-f22 and s5 unset). */
#define BUILT_AS_CXX
#include "creature.h"
#include "attach.h"
#include "collision.h"
#include "system.h"
#include "rand.h"
#include "maths.h"

/* A vector as the original keeps one: 16 bytes, the last word unused (inferred: the frame's slots, the actor's fields). */
typedef struct { RwV3d v; float unused; } __attribute__((aligned(16))) PaddedVec;

/* The creature's data block at actor +0x168, only the words this function reads. */
typedef struct DeathData {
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
    int effect;                  /* +0x44 (+0x1ac) an effect id, 0 none */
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
    float damage_scale;          /* +0xa4 (+0x20c) */
} DeathData;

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

void creature_death_blast(Creature *creature)
{
    Actor *self = (Actor *)creature;
    DeathData *data = (DeathData *)ACTOR_DATA(creature);
    PaddedVec centre;
    float inner, radius, falloff;
    int damage;

    actor_send_message(self, self, MSG_AIM_POINT, (int)&centre, 0);
    if (data->effect)
        effect_start(self, data->effect, creature->attach ? actor_target_position(creature->attach) : &creature->pos, 0, 0.0f, 0);
    if (creature->type == 41 || creature->type == 57 || creature->type == 56) {
        if (creature->type == 41) {
            inner = 5.0f;
            radius = 5.0f;
            falloff = 20.0f;
            damage = (int)(data->damage_scale * 600.0f);
        } else {
            radius = 2.5f;
            inner = 1.5f;
            falloff = 5.0f;
            damage = (int)(data->damage_scale * 20.0f);
        }
        if (data->effect == 0) {
            PaddedVec v3, gap, v1, v2;   /* gap: the original leaves its slot empty (verified) */

            {
                RwV3d unused;   /* a 12-byte temporary the original frees before the colours (inferred: the slots) */
            }
            {
                RwRGBA colour_a, colour_b;

                set_vec3(&v3.v, 0.0f, 0.0f, 0.0f);
                set_vec3(&v1.v, 0.0f, 0.1f, 0.0f);
                set_vec3(&v2.v, 0.0f, 0.5f, 0.0f);
                colour_a = creature_blast_colour_a;
                colour_b = creature_blast_colour_b;
                {
                    PaddedVec a0, a1, a2, a3;

                    copy_vec3(&a0.v, &centre.v);
                    copy_vec3(&a1.v, &v1.v);
                    copy_vec3(&a2.v, &v2.v);
                    copy_vec3(&a3.v, &v3.v);
                    {
                        PaddedVec unused;   /* another, before the colours' copies */
                    }
                    explosion_spawn(&a0.v, 0, inner, 0.333f, 1.0f, &a1.v, &a2.v, colour_a, colour_b, &a3.v, 0, 0);
                }
            }
        }
        actor_play_sound(rand_int_range(294, 296), self, 0, 0.0f, 0.0f, 0);
    } else if (creature->type == 35 || creature->type == 28) {
        radius = 2.5f;
        inner = 1.5f;
        falloff = 5.0f;
        damage = (int)(data->damage_scale * 20.0f);
        if (data->effect == 0) {
            PaddedVec v3, v1, v2;
            RwRGBA colour_a, colour_b;
            PaddedVec pos;

            set_vec3(&v3.v, 0.0f, 1.0f, 0.0f);
            v1.v.x = 0.0f;
            v1.v.y = 0.33333334f;
            v1.v.z = 0.0f;
            set_vec3(&v2.v, 0.0f, 0.1f, 0.0f);
            colour_a = creature_blast_colour_c;
            colour_b = creature_blast_colour_d;
            copy_vec3(&pos.v, creature->attach ? actor_target_position(creature->attach) : &creature->pos);
            pos.v.y -= 0.5f;
            {
                PaddedVec a0, a1, a2, a3, t3;

                copy_vec3(&a0.v, &pos.v);
                copy_vec3(&a1.v, &v1.v);
                copy_vec3(&a2.v, &v2.v);
                copy_vec3(&t3.v, &v3.v);
                a3 = t3;
                explosion_spawn(&a0.v, 4, 1.5f, 2.25f, 5.5f, &a1.v, &a2.v, colour_a, colour_b, &a3.v, 0, 0);
            }
        }
        actor_play_sound(rand_int_range(297, 299), self, 0, 0.0f, 0.0f, 0);
    }
    creature->flags |= 0x80;
    {
        CreatureHit hit;
        ActorQuery query;
        Actor *other;

        hit.type = 4;
        hit.joint = 0;
        actor_query_init_ret(&query, 0, &centre.v, radius, 360.0f);
        actor_query_set_filter(&query, 167);
        actor_query_set_options(&query, 1);
        while ((other = actor_query_iterate(&query)) != 0) {
            PaddedVec at;

            if (other == self)
                continue;
            copy_vec3(&at.v, other->attach ? actor_target_position(other->attach) : &other->pos);
            {
                float h = other->height;

                if (at.v.y < centre.v.y) {
                    if (at.v.y + h < centre.v.y)
                        at.v.y += h;
                    else
                        at.v.y = centre.v.y;
                }
            }
            if (collision_line_clear(&at.v, &centre.v)) {
                PaddedVec a, b;
                float d;

                copy_vec3(&a.v, &centre.v);
                copy_vec3(&b.v, &at.v);
                d = vec3_distance_inline(&a.v, &b.v);
                if (d < radius) {
                    if (d <= inner)
                        hit.damage = damage;
                    else
                        hit.damage = (unsigned int)((float)damage - (d - inner) * falloff);
                    if (hit.damage > 0)
                        actor_send_message(other, self, MSG_HIT, (int)&hit, 0);
                }
            }
        }
    }
    creature->health = 0;
}
