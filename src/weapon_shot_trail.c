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
    char unknown_00[0x1c];
    unsigned int mode_flags;     /* +0x1c (+0x184) */
    unsigned int tint;           /* +0x20 (+0x188) */
    char unknown_24[0xd0 - 0x24];
    int shot_count;              /* +0xd0 (+0x238) */
    char unknown_d4[0xe8 - 0xd4];
    int beam;                    /* +0xe8 (+0x250) */
} ShotData;

/* A colour from its four numbers. */
static __inline__ void set_colour(RwRGBA *c, unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha)
{
    c->red = red;
    c->green = green;
    c->blue = blue;
    c->alpha = alpha;
}

static __inline__ void set_vec3(RwV3d *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

/* A vector's length on the FPU. */
static __inline__ float length_of(RwV3d *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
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

/* A colour from its four numbers. */
static __inline__ void set_colour2(RwRGBA *c, int red, int green, int blue, int alpha)
{
    c->red = red;
    c->green = green;
    c->blue = blue;
    c->alpha = alpha;
}

static __inline__ float dot_vec3(RwV3d *a, RwV3d *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float length_of2(RwV3d *v)
{
    float r = sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);

    return r;
}

/* A vector by value: a copy of one. */
static __inline__ PaddedVec vec_of(RwV3d *v)
{
    PaddedVec r;

    copy_vec3(&r.v, v);
    return r;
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
                data->beam = beam_create(&a.v, &b.v, colour, 0.025f, 0.025f, 1, 0.05f, 0.2f, -255.0f) + 1;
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
                    explosion_spawn(0.5f, 1.0f, 1.0f, &a0.v, 3, &a1.v, &a2.v, colour_a, colour_b, &a3.v, 0, 0);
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
