/* particle_trail_emit 0x1c3e80: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since its vectors
 * are 16-byte ones declared where they are used, with whole-vector helpers and the game's inline length, and it is
 * built as C++).
 * Adds `count` particles to the trail burst `handle` along one update (1/30 s): each starts where the moving point
 * is at its fraction of the step (position and velocity advanced by the acceleration), with a random velocity across
 * the direction of travel scaled by its length, a random spin and the trail colour range's start colour. */
#define BUILT_AS_CXX
#include "ammo.h"
#include "burst.h"
#include "rand.h"
#include "system.h"

/* A vector as the original keeps one: 16 bytes, the last word unused (inferred: the frame's slots, the actor's fields). */
typedef struct { RwV3d v; float unused; } __attribute__((aligned(16))) PaddedVec;

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void set_vec3(RwV3d *dst, float x, float y, float z)
{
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

static __inline__ void times_vec3(RwV3d *dst, RwV3d *v, float k)
{
    float x = k * v->x;
    float y = k * v->y;
    float z = k * v->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ void cross_vec3(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    float x = a->y * b->z - a->z * b->y;
    float y = a->z * b->x - a->x * b->z;
    float z = a->x * b->y - a->y * b->x;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ float dot_vec3(RwV3d *a, RwV3d *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

void particle_trail_emit(int handle, RwV3d *position, RwV3d *velocity, RwV3d *accel, int count, float life, float start_size, float growth)
{
    PaddedVec vel;
    PaddedVec pos;
    PaddedVec none;              /* set to zero and never read (verified: the original stores the zeros) */
    float dt;
    float size;
    int i;

    /* The declarations further down follow the original's stack slots. */
    copy_vec3(&vel.v, velocity);
    copy_vec3(&pos.v, position);
    set_vec3(&none.v, 0.0f, 0.0f, 0.0f);
    dt = 0.033333335f / (float)count;
    float length = vec3_length_inline(&vel.v);
    PaddedVec r;
    PaddedVec a;                 /* two unit vectors across the direction of travel */
    PaddedVec b;
    float squared;
    do {
        r.v.x = (float)rand();
        r.v.y = (float)rand();
        r.v.z = (float)rand();
        cross_vec3(&a.v, velocity, &r.v);
        squared = dot_vec3(&r.v, &r.v);
    } while (squared < 1e-6);
    cross_vec3(&b.v, velocity, &a.v);
    vec3_normalize_inline(&b.v);
    vec3_normalize_inline(&a.v);
    size = start_size;
    for (i = 0; i < count; i++) {
        Vec4f colour __attribute__((aligned(16)));
        PaddedVec v;
        float grow;
        float life_scale;
        float scatter;
        float spin;
        int angle;

        colour = *(Vec4f *)particle_colour_range_a;
        grow = rand_bell() * 0.5f + 1.0f;
        angle = rand_angle();
        scatter = rand_float_range(0.125f, 1.0f) * length * dt;
        life_scale = rand_bell() * 0.1f + 1.0f;
        v.v.x = (a.v.x * cos_table[angle & TURN_MASK] + b.v.x * sin_table[angle & TURN_MASK]) * scatter;
        v.v.y = (a.v.y * cos_table[angle & TURN_MASK] + b.v.y * sin_table[angle & TURN_MASK]) * scatter + rand_bell() * growth * 2.0f;
        v.v.z = (a.v.z * cos_table[angle & TURN_MASK] + b.v.z * sin_table[angle & TURN_MASK]) * scatter;
        spin = rand_float_range(-360.0f, 360.0f);
        particle_burst_add(handle, &pos.v, &v.v, size * grow, &colour, growth * grow, -life * life_scale, spin, rand_bell() * 30.0f, 0);
        size += growth * dt;
        {
            PaddedVec gain;
            PaddedVec step;
            PaddedVec fall;

            times_vec3(&step.v, &vel.v, dt);
            times_vec3(&fall.v, accel, 0.5f * dt * dt);
            pos.v.x += step.v.x + fall.v.x;
            pos.v.y += step.v.y + fall.v.y;
            pos.v.z += step.v.z + fall.v.z;
            times_vec3(&gain.v, accel, dt);
            add_vec3(&vel.v, &vel.v, &gain.v);
        }
    }
}
