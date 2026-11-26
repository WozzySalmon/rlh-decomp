/* explosion_puff_cloud_start 0x1d5228: byte for byte the original's (match_check.py: MATCH, 2026-11-25, v3
 * helpers, colour unpack and local half).
 * Starts an explosion's puff cloud: a particle burst of 2 x count puffs, the
 * first at the explosion's point, the rest along random directions; the colour fades from colour A to colour B
 * over the ramp. */
#include "explosion.h"
#include "burst.h"
#include "maths.h"
#include "platform.h"
#include "rand.h"

static __inline__ void v3_set(RwV3d *o, float x, float y, float z)
{
    o->x = x;
    o->y = y;
    o->z = z;
}

static __inline__ void v3_copy(RwV3d *o, RwV3d *v)
{
    o->x = v->x;
    o->y = v->y;
    o->z = v->z;
}

static __inline__ void v3_scale(RwV3d *o, RwV3d *v, float k)
{
    o->x = k * v->x;
    o->y = k * v->y;
    o->z = k * v->z;
}

static __inline__ void v3_add(RwV3d *o, RwV3d *a, RwV3d *b)
{
    o->x = a->x + b->x;
    o->y = a->y + b->y;
    o->z = a->z + b->z;
}

void explosion_puff_cloud_start(float size, Actor *actor, int count)
{
    ExplosionData *e = EXPLOSION(actor);
    RwV3d *at;
    RwV3d origin, zero, drift;
    Vec4f col_a, col_b, rates;
    RwV3d dir, pos, vel, step_v, step_p;
    float ramp;
    float start0, rate0, half;
    unsigned int ca, cb;
    int burst, i, total;

    if (actor->attach)
        at = actor_target_position(actor->attach);
    else
        at = &actor->pos;
    total = count * 2;
    v3_copy(&origin, at);
    v3_set(&zero, 0.0f, 0.0f, 0.0f);
    drift.x = e->drift.x;
    drift.y = e->drift.y;
    drift.z = e->drift.z;
    ramp = e->ramp;
    ca = *(unsigned int *)e->colour_a;
    cb = *(unsigned int *)e->colour_b;
    col_a.v[0] = (float)e->colour_a[0];
    col_a.v[1] = (float)e->colour_a[1];
    col_a.v[2] = (float)(int)((ca & 0xff0000) >> 16);
    col_a.v[3] = (float)(int)(ca >> 24);
    col_b.v[0] = (float)e->colour_b[0];
    col_b.v[1] = (float)e->colour_b[1];
    col_b.v[2] = (float)(int)((cb & 0xff0000) >> 16);
    col_b.v[3] = (float)(int)(cb >> 24);
    rates.v[0] = (col_b.v[0] - col_a.v[0]) / ramp;
    rates.v[1] = (col_b.v[1] - col_a.v[1]) / ramp;
    rates.v[2] = (col_b.v[2] - col_a.v[2]) / ramp;
    rates.v[3] = (col_b.v[3] - col_a.v[3]) / ramp;
    /* nudge: assigning 0.5f after the attach call keeps it in $f25 across the burst alloc and loop */
    half = 0.5f;
    burst = particle_burst_alloc(total, &zero, 0.0f, &rates, e->life, 0.0f, half, 0.0f);
    e->burst = burst;
    for (i = 0; i < total; i++) {
        float s = size * (rand_bell() * 0.1f + 1.0f);
        float start = s * 0.1f;
        float rate = (s - start) / ramp;

        if (i == 0) {
            start0 = start;
            rate0 = rate;
            v3_copy(&pos, &origin);
            v3_copy(&vel, &zero);
        } else {
            int first = rand_angle();
            int second = rand_angle();
            float cx = cos_table[second & TURN_MASK] * sin_table[first & TURN_MASK];
            float cy = sin_table[second & TURN_MASK] * sin_table[first & TURN_MASK];
            float cz = cos_table[first & TURN_MASK];
            float d = (start + start0) * half;
            float v = (rate + rate0) * half;

            v3_set(&dir, cx, cy, cz);
            v3_scale(&step_p, &dir, d);
            v3_add(&pos, &origin, &step_p);
            v3_scale(&step_v, &dir, v);
            v3_copy(&vel, &step_v);
            vel.x = vel.x * (rand_bell() * 0.1f + 1.0f);
            vel.y = vel.y * (rand_bell() * 0.1f + 1.0f);
            vel.z = vel.z * (rand_bell() * 0.1f + 1.0f);
        }
        v3_add(&vel, &vel, &drift);
        particle_burst_add(burst, &pos, &vel, start, &col_a, rate, 0.0f, 0.0f, 0.0f, 0);
    }
}
