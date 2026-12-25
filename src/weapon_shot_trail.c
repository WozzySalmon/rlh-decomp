/* weapon_shot_trail 0x146230: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since its colours and
 * vectors go to beam_create and explosion_spawn as copies made at the call, its frame is scoped 16-byte vectors with
 * maths.h's inline VU0 helpers, and it is built as C++).
 * The visible trail of a shot from the muzzle (or `from`) to `end`, by the weapon's mode_flags: 0x100 a beam (made
 * once, then moved) and a flash at the end, 0x400 a row of smoke streaks along the shot, otherwise (every third
 * shot) a spark streak. Weapons with neither bit leave nothing. `point`, when given, is the hit position for the
 * flash (inferred). */
#define BUILT_AS_CXX
#include "ammo.h"
#include "explosion.h"
#include "weapon.h"
#include "camera.h"
#include "fx.h"
#include "sound.h"
#include "system.h"
#include "maths.h"

/* A vector as the original keeps one: 16 bytes, the last word unused (inferred: the frame's slots, the actor's fields). */
typedef struct { RwV3d v; float unused; } __attribute__((aligned(16))) PaddedVec;

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

/* The weapon data block at actor +0x168, only the words this function reads. */
typedef struct ShotData {
    int model;                   /* +0x00 as weapon.h's Weapon at this offset (verified: offsets) */
    int section;                 /* +0x04 as weapon.h's Weapon at this offset (verified: offsets) */
    char unknown_08[0x0c];       /* +0x08 nothing uses it by name; its meaning is open */
    int stack_count;             /* +0x14 as weapon.h's Weapon at this offset (verified: offsets) */
    float pickup_size;           /* +0x18 as weapon.h's Weapon at this offset (verified: offsets) */
    unsigned int mode_flags;     /* +0x1c (+0x184) */
    unsigned int tint;           /* +0x20 (+0x188) */
    int ammo;                    /* +0x24 as weapon.h's Weapon at this offset (verified: offsets) */
    int cost;                    /* +0x28 as weapon.h's Weapon at this offset (verified: offsets) */
    int damage;                  /* +0x2c as weapon.h's Weapon at this offset (verified: offsets) */
    int hit_kind;                /* +0x30 as weapon.h's Weapon at this offset (verified: offsets) */
    float lock_range;            /* +0x34 as weapon.h's Weapon at this offset (verified: offsets) */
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
    int alt_damage;              /* +0x5c as weapon.h's Weapon at this offset (verified: offsets) */
    int alt_hit_kind;            /* +0x60 as weapon.h's Weapon at this offset (verified: offsets) */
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
    int hit_sound;               /* +0xac as weapon.h's Weapon at this offset (verified: offsets) */
    int alt_hit_sound;           /* +0xb0 as weapon.h's Weapon at this offset (verified: offsets) */
    int creature_hit_sound;      /* +0xb4 as weapon.h's Weapon at this offset (verified: offsets) */
    int alt_creature_hit_sound;  /* +0xb8 as weapon.h's Weapon at this offset (verified: offsets) */
    int recharge_rate;           /* +0xbc as weapon.h's Weapon at this offset (verified: offsets) */
    float lock_duration;         /* +0xc0 as weapon.h's Weapon at this offset (verified: offsets) */
    char unknown_c4[0x04];       /* +0xc4 nothing uses it by name; its meaning is open */
    float wait;                  /* +0xc8 as weapon.h's Weapon at this offset (verified: offsets) */
    float alt_wait;              /* +0xcc as weapon.h's Weapon at this offset (verified: offsets) */
    int shot_count;              /* +0xd0 (+0x238) */
    int alt_counter;             /* +0xd4 as weapon.h's Weapon at this offset (verified: offsets) */
    Actor *effect_actor;         /* +0xd8 as weapon.h's Weapon at this offset (verified: offsets) */
    float effect_timer;          /* +0xdc as weapon.h's Weapon at this offset (verified: offsets) */
    int effect_handle;           /* +0xe0 as weapon.h's Weapon at this offset (verified: offsets) */
    char unknown_e4[0x04];       /* +0xe4 nothing uses it by name; its meaning is open */
    int beam;                    /* +0xe8 (+0x250) */
} ShotData;

static __inline__ void set_vec3(RwV3d *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

/* o = a - (x, y, z). */
static __inline__ void sub_xyz(RwV3d *o, RwV3d *a, float bx, float by, float bz)
{
    float x = a->x - bx;
    float y = a->y - by;
    float z = a->z - bz;

    o->x = x;
    o->y = y;
    o->z = z;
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

static __inline__ void scale_vec3(RwV3d *dst, RwV3d *v, float k)
{
    dst->x = k * v->x;
    dst->y = k * v->y;
    dst->z = k * v->z;
}

static __inline__ void neg_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = -src->x;
    dst->y = -src->y;
    dst->z = -src->z;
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

/* o = v x k, worked out in a vector of its own. */
static __inline__ void set_scaled(RwV3d *o, RwV3d *v, float k)
{
    RwV3d p;

    scale_vec3(&p, v, k);
    copy_vec3(o, &p);
}

/* o = -v, worked out in a vector of its own. */
static __inline__ void set_neg(RwV3d *o, RwV3d *v)
{
    RwV3d r;

    neg_vec3(&r, v);
    copy_vec3(o, &r);
}

static __inline__ void div_vec3(RwV3d *v, float k)
{
    v->x = v->x / k;
    v->y = v->y / k;
    v->z = v->z / k;
}

void weapon_shot_trail(Weapon *weapon, RwV3d *end, RwV3d *from, RwV3d *point)
{
    ShotData *data = (ShotData *)ACTOR_DATA(&weapon->actor);
    PaddedVec muzzle;
    RwRGBA colour;

    if (!(data->mode_flags & 0x104))
        return;
    if (from)
        copy_vec3(&muzzle.v, from);
    else if (!weapon_muzzle_position(weapon, &muzzle.v))
        return;
    colour.blue = data->tint;
    colour.green = (data->tint & 0xff00) >> 8;
    colour.red = data->tint >> 16;
    colour.alpha = 255;
    if (data->mode_flags & 0x100) {
        RwRGBA colour_a;
        RwRGBA colour_b;

        colour_a = colour;
        colour_b = colour;
        colour_a.alpha = 255;
        colour_b.alpha = 0;
        if (scope_view_active) {
            PaddedVec eye;

            camera_eye_position(&eye.v, &game_camera);
            copy_vec3(&muzzle.v, &eye.v);
            muzzle.v.y -= 0.1f;
        }
        {
            PaddedVec step;
            PaddedVec dir;
            float ex = end->x;
            float ey = end->y;
            float ez = end->z;

            sub_xyz(&dir.v, &muzzle.v, ex, ey, ez);
            vec3_normalize_inline(&dir.v);
            set_scaled(&step.v, &dir.v, 0.1f);
            if (data->beam == 0 || scope_view_active) {
                PaddedVec a;
                PaddedVec b;

                copy_vec3(&a.v, &muzzle.v);
                set_vec3(&b.v, ex, ey, ez);
                {
                    PaddedVec unused;   /* a 16-byte temporary the original frees before the colour's copy (inferred: the slots) */
                }
                data->beam = beam_create(&a.v, 0.025f, &b.v, 0.025f, colour, 0.05f, 1, 0.2f, -255.0f) + 1;
            } else {
                beam_set_endpoints(data->beam - 1, &muzzle.v, end, 1);
            }
            if (point)
                copy_vec3(&dir.v, point);
            {
                PaddedVec a0, a1, a2;

                copy_vec3(&a0.v, end);
                copy_vec3(&a1.v, &step.v);
                {
                    PaddedVec t2;

                    copy_vec3(&t2.v, &step.v);
                    a2 = t2;
                }
                {
                    PaddedVec a3, t3;

                    copy_vec3(&t3.v, &dir.v);
                    a3 = t3;
                    explosion_spawn(&a0.v, 3, 0.5f, 1.0f, 1.0f, &a1.v, &a2.v, colour_a, colour_b, &a3.v, 0, 0);
                }
            }
        }
    } else if (data->mode_flags & 0x400) {
        PaddedVec d;
        PaddedVec back;
        float len;
        float step;
        int count;
        int i;

        sub_vec3(&d.v, end, &muzzle.v);
        len = sqrtf(d.v.x * d.v.x + d.v.y * d.v.y + d.v.z * d.v.z);
        step = 2.0f;
        count = (int)((len - 1.0f) / step);
        vec3_normalize_inline(&d.v);
        scale_vec3(&d.v, &d.v, step);
        set_neg(&back.v, &d.v);
        {
            PaddedVec pos;

            add_vec3(&pos.v, &muzzle.v, &d.v);
            colour.alpha = 128;
            for (i = 0; i < count; i++) {
                shot_smoke_streak(&pos.v, &back.v, (unsigned char *)&colour, 0.1f, 3.0f, (float)i * 0.1f, 1.5f, -42.666668f, 0.25f, 0, 0.25f);
                add_vec3(&pos.v, &pos.v, &d.v);
            }
        }
    } else if (data->shot_count % 3 == 0) {
        PaddedVec d;
        float len;

        sub_vec3(&d.v, end, &muzzle.v);
        len = vec3_length_inline(&d.v) / 40.0f;
        div_vec3(&d.v, len);
        impact_spark_streak_add(&muzzle.v, &d.v, (unsigned char *)&colour, 1, 0, len, 0.0f);
    }
}
