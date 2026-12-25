/* weapon_lock_on 0x146ad8: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since its vectors are
 * scoped 16-byte locals moved by whole-vector inline helpers, the distance is maths.h's inline VU0 one, and it is
 * built as C++: its sibling scopes share stack slots).
 * A shot hit `hit`. Works out where (the given point, the water's surface for water, else asks the actor by message
 * 0x7e), leaves the shot trail, and if the hit is within the weapon's lock range plus the actor's body radius and
 * the weapon does damage: records the hit actor, then for water ripples and sparks, otherwise sparks, a hit sound
 * and message 10 (the damage) to the actor. */
#define BUILT_AS_CXX
#include "weapon.h"
#include "creature.h"
#include "actor_kind.h"
#include "water.h"
#include "attach.h"
#include "body.h"
#include "fx.h"
#include "system.h"
#include "maths.h"

/* A vector as the original keeps one: 16 bytes, the last word unused (inferred: the frame's slots, the actor's fields). */
typedef struct { RwV3d v; float unused; } PaddedVec;

/* The weapon data block at actor +0x168, only the words this function reads. */
typedef struct LockData {
    int model;                   /* +0x00 as weapon.h's Weapon at this offset (verified: offsets) */
    int section;                 /* +0x04 as weapon.h's Weapon at this offset (verified: offsets) */
    char unknown_08[0x0c];       /* +0x08 nothing uses it by name; its meaning is open */
    int stack_count;             /* +0x14 as weapon.h's Weapon at this offset (verified: offsets) */
    float pickup_size;           /* +0x18 as weapon.h's Weapon at this offset (verified: offsets) */
    unsigned int mode_flags;     /* +0x1c as weapon.h's Weapon at this offset (verified: offsets) */
    unsigned int tint;           /* +0x20 as weapon.h's Weapon at this offset (verified: offsets) */
    int ammo;                    /* +0x24 as weapon.h's Weapon at this offset (verified: offsets) */
    int cost;                    /* +0x28 as weapon.h's Weapon at this offset (verified: offsets) */
    int damage;                  /* +0x2c (+0x194) */
    int hit_kind;                /* +0x30 (+0x198) */
    float lock_range;            /* +0x34 (+0x19c) */
    float inner_radius;          /* +0x38 as weapon.h's Weapon at this offset (verified: offsets) */
    float falloff;               /* +0x3c as weapon.h's Weapon at this offset (verified: offsets) */
    float fire_rate;             /* +0x40 as weapon.h's Weapon at this offset (verified: offsets) */
    int capacity;                /* +0x44 as weapon.h's Weapon at this offset (verified: offsets) */
    int burst_limit;             /* +0x48 as weapon.h's Weapon at this offset (verified: offsets) */
    float fire_range;            /* +0x4c as weapon.h's Weapon at this offset (verified: offsets) */
    int projectile_type;         /* +0x50 the projectile type handed to ammo_create, 0 none; 0x71 also picks shell
                                  * model 0x77 (verified: weapon_spawn_projectile, weapon_eject_shell) */
    char unknown_54[0x04];       /* +0x54 nothing uses it by name; its meaning is open */
    int alt_cost;                /* +0x58 as weapon.h's Weapon at this offset (verified: offsets) */
    int alt_damage;              /* +0x5c (+0x1c4) */
    int alt_hit_kind;            /* +0x60 (+0x1c8) */
    float alt_lock_range;        /* +0x64 as weapon.h's Weapon at this offset (verified: offsets) */
    float alt_inner_radius;         /* +0x68 as weapon.h's Weapon at this offset (verified: offsets) */
    float alt_falloff;         /* +0x6c as weapon.h's Weapon at this offset (verified: offsets) */
    float alt_fire_rate;         /* +0x70 as weapon.h's Weapon at this offset (verified: offsets) */
    char unknown_74[0x04];       /* +0x74 nothing uses it by name; its meaning is open */
    int alt_burst_limit;         /* +0x78 as weapon.h's Weapon at this offset (verified: offsets) */
    float alt_fire_range;        /* +0x7c as weapon.h's Weapon at this offset (verified: offsets) */
    int alt_projectile_type;     /* +0x80 the alternate fire's projectile type handed to ammo_create, 0 none; 0x71 also
                                  * picks shell model 0x77 (verified: weapon_spawn_projectile, weapon_eject_shell) */
    char unknown_84[0x04];       /* +0x84 nothing uses it by name; its meaning is open */
    float knockback;             /* +0x88 as weapon.h's Weapon at this offset (verified: offsets) */
    int max_damage;              /* +0x8c as weapon.h's Weapon at this offset (verified: offsets) */
    int max_capacity;            /* +0x90 as weapon.h's Weapon at this offset (verified: offsets) */
    int max_burst_limit;         /* +0x94 as weapon.h's Weapon at this offset (verified: offsets) */
    int fire_effect;             /* +0x98 as weapon.h's Weapon at this offset (verified: offsets) */
    int alt_fire_effect;         /* +0x9c as weapon.h's Weapon at this offset (verified: offsets) */
    int fire_sound;              /* +0xa0 as weapon.h's Weapon at this offset (verified: offsets) */
    int alt_fire_sound;          /* +0xa4 as weapon.h's Weapon at this offset (verified: offsets) */
    int reload_sound;            /* +0xa8 as weapon.h's Weapon at this offset (verified: offsets) */
    int hit_sound;               /* +0xac (+0x214) */
    int alt_hit_sound;           /* +0xb0 (+0x218) */
    int creature_hit_sound;      /* +0xb4 (+0x21c) sound of a hit on a creature (verified: weapon_lock_on) */
    int alt_creature_hit_sound;  /* +0xb8 (+0x220) the alternate fire's, 0: the primary's (verified: weapon_lock_on) */
    int recharge_rate;           /* +0xbc as weapon.h's Weapon at this offset (verified: offsets) */
    float lock_duration;         /* +0xc0 as weapon.h's Weapon at this offset (verified: offsets) */
    char unknown_c4[0x04];       /* +0xc4 nothing uses it by name; its meaning is open */
    float wait;                  /* +0xc8 as weapon.h's Weapon at this offset (verified: offsets) */
    float alt_wait;              /* +0xcc as weapon.h's Weapon at this offset (verified: offsets) */
    int burst_shots;             /* +0xd0 as weapon.h's Weapon at this offset (verified: offsets) */
    int alt_counter;             /* +0xd4 as weapon.h's Weapon at this offset (verified: offsets) */
    Actor *effect_actor;         /* +0xd8 as weapon.h's Weapon at this offset (verified: offsets) */
    float effect_timer;          /* +0xdc as weapon.h's Weapon at this offset (verified: offsets) */
    int effect_handle;           /* +0xe0 as weapon.h's Weapon at this offset (verified: offsets) */
    char unknown_e4[0x04];       /* +0xe4 nothing uses it by name; its meaning is open */
    int beam;                    /* +0xe8 as weapon.h's Weapon at this offset (verified: offsets) */
    int shots_fired;             /* +0xec as weapon.h's Weapon at this offset (verified: offsets) */
    Actor *last_hit;             /* +0xf0 (+0x258) */
} LockData;

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void scale_vec3(RwV3d *dst, RwV3d *v, float k)
{
    dst->x = k * v->x;
    dst->y = k * v->y;
    dst->z = k * v->z;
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

/* The distance between two points, each copied first. */
static __inline__ float point_distance(RwV3d *p, RwV3d *q)
{
    RwV3d a;
    RwV3d b;

    copy_vec3(&a, p);
    copy_vec3(&b, q);
    return vec3_distance_inline(&a, &b);
}

void weapon_lock_on(Weapon *weapon, Actor *hit, int alt, RwV3d *point, int a4)
{
    Actor *actor = &weapon->actor;
    LockData *data = (LockData *)ACTOR_DATA(actor);
    PaddedVec p;        /* the point hit */
    PaddedVec unused;   /* the original leaves this slot empty (verified) */
    PaddedVec q;        /* the way the shot flies, set when it meets water */
    int water = 0;

    if (point == 0 || a4 == 0) {
        if (hit->kind == KIND_WATER) {
            PaddedVec r;

            if (point) {
                copy_vec3(&p.v, point);
            } else {
                RwV3d *from = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
                float range = data->lock_range;
                PaddedVec end;
                PaddedVec d;
                PaddedVec f;

                if (actor->attach)
                    copy_vec3(&f.v, &((RwMatrix *)path_point_position(actor->attach))->at);
                else
                    copy_vec3(&f.v, &actor->forward);
                scale_vec3(&d.v, &f.v, range);
                add_vec3(&end.v, from, &d.v);
                copy_vec3(&p.v, &end.v);
            }
            water = 1;
            if (water_segment_test(hit, actor->attach ? actor_target_position(actor->attach) : &actor->pos, &p.v, &r.v)) {
                PaddedVec f;

                if (actor->attach)
                    copy_vec3(&f.v, &((RwMatrix *)path_point_position(actor->attach))->at);
                else
                    copy_vec3(&f.v, &actor->forward);
                copy_vec3(&q.v, &f.v);
                copy_vec3(&p.v, &r.v);
            }
        } else if (point == 0 || (hit->class_flags & 0x87) != 0) {
            actor_send_message(hit, actor, MSG_AIM_POINT, (int)&p, point);
        } else {
            copy_vec3(&p.v, point);
        }
    } else {
        copy_vec3(&p.v, point);
    }
    {
        PaddedVec r;

        copy_vec3(&r.v, &p.v);
        weapon_shot_trail(weapon, &r.v, 0, 0);
    }
    {
        float dist = point_distance(actor->attach ? actor_target_position(actor->attach) : &actor->pos, &p.v);
        float radius = hit->body ? ((Body *)hit->body)->radius : 0.0f;

        if (data->lock_range + radius < dist)
            return;
    }
    if (data->damage <= 0)
        return;
    data->last_hit = hit;
    if (water) {
        PaddedVec r;

        neg_vec3(&r.v, &q.v);
        water_shot_ripple(hit, &p.v, 1.0f);
        if (data->hit_kind != 9)
            impact_sparks(&p.v, 3, 2.0f, 8, 4.905000209808350f, 0, &q.v, &r.v, 0);
        return;
    }
    if (hit->kind != KIND_CREATURE && hit->kind != KIND_PLAYER && hit->kind != KIND_NPC && hit->kind != KIND_VERMIN
        && data->hit_kind != 9) {
        PaddedVec r;

        if (actor->attach)
            copy_vec3(&r.v, &((RwMatrix *)path_point_position(actor->attach))->at);
        else
            copy_vec3(&r.v, &actor->forward);
        impact_sparks(&p.v, 3, 2.0f, 8, 4.905000209808350f, 0, &r.v, &r.v, 0);
    }
    {
        CreatureHit r;

        if (alt == 0) {
            r.damage = data->damage;
            r.type = data->hit_kind;
        } else {
            r.damage = data->alt_damage;
            r.type = data->alt_hit_kind;
        }
        r.joint = 0;
        if (hit->class_flags == 4) {
            int sound;

            if (alt == 0 || (sound = data->alt_creature_hit_sound) == 0)
                sound = data->creature_hit_sound;
            weapon_play_impact_variant(hit, sound);
        } else {
            PaddedVec t;

            copy_vec3(&t.v, hit->attach ? actor_target_position(hit->attach) : &hit->pos);
            weapon_play_impact(&t.v, alt && data->alt_hit_sound ? data->alt_hit_sound : data->hit_sound);
        }
        actor_send_message(hit, actor, MSG_HIT, (int)&r, 0);
    }
}
