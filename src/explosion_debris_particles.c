/* explosion_debris_particles 0x1d5868: starts an explosion's debris. Allocates a particle burst of 2 * count
 * particles (stored as the explosion's burst slot) whose colour steps from colour_a to colour_b over the ramp
 * time, then adds each particle at the explosion's point, flung along a random direction built from two random
 * unit vectors perpendicular to `direction` (scaled by size) and `direction` itself (scaled by speed), with
 * bell-shaped jitter of 10% per axis, plus the explosion's drift (verified flow; roles inferred). */
/* NO MATCH (match_check.py, 2026-11-19: 71 words differ, ours 314 words, original 314; replays: gate.py swap, see
 * the commit). The loop is the original's instruction for instruction: the direction built in memory by small
 * vector helpers (scale as k * v, add, copy), each part (basis a, basis b, along) in its own temporary, the sum
 * scaled by 1 / ramp into a temporary and copied to the velocity; the basis vectors scaled before `along`. The
 * setup is explosion_puff_cloud_start's (verified: the same words), with the same open difference: the order of
 * the colour conversions and stores before particle_burst_alloc. */
#include "explosion.h"
#include "burst.h"
#include "maths.h"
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

void explosion_debris_particles(Actor *actor, int count, RwV3d *direction, float size, float speed)
{
    ExplosionData *e = EXPLOSION(actor);
    RwV3d *at;
    RwV3d origin, zero, drift;
    Vec4f col_a, col_b, rates;
    RwV3d basis_a, basis_b, along, sum, pos, vel, step, sum1, part_a, part_b, part_c;
    float ramp;
    float half;
    unsigned int ca, cb;
    int burst, i, total;

    if (actor->attach)
        at = actor_target_position(actor->attach);
    else
        at = &actor->pos;
    total = count * 2;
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
    half = 0.5f;
    v3_copy(&origin, at);
    drift.x = e->drift.x;
    drift.y = e->drift.y;
    drift.z = e->drift.z;
    rates.v[0] = (col_b.v[0] - col_a.v[0]) / ramp;
    rates.v[1] = (col_b.v[1] - col_a.v[1]) / ramp;
    rates.v[2] = (col_b.v[2] - col_a.v[2]) / ramp;
    rates.v[3] = (col_b.v[3] - col_a.v[3]) / ramp;
    v3_set(&zero, 0.0f, 0.0f, 0.0f);
    burst = particle_burst_alloc(total, &zero, &rates, 0.0f, e->life, 0.0f, half, 0.0f);
    e->burst = burst;
    random_perpendicular_basis(direction, &basis_a, &basis_b);
    basis_a.x = basis_a.x * size;
    basis_a.y = basis_a.y * size;
    basis_a.z = basis_a.z * size;
    basis_b.x = basis_b.x * size;
    basis_b.y = basis_b.y * size;
    basis_b.z = basis_b.z * size;
    v3_scale(&sum, direction, speed);
    v3_copy(&along, &sum);
    for (i = 0; i < total; i++) {
        float s = size * (rand_bell() * 0.25f + 1.0f);
        float start = s * 0.5f;
        float rate = ((s - start) / ramp) * 0.5f;
        int first = rand_angle();
        int second = rand_angle();
        float c1 = sin_table[second & 0x7ff] * cos_table[first & 0x7ff];
        float c2 = sin_table[second & 0x7ff] * sin_table[first & 0x7ff];
        float c3 = cos_table[second & 0x7ff];

        v3_scale(&part_a, &basis_a, c1);
        v3_scale(&part_b, &basis_b, c2);
        v3_add(&sum1, &part_a, &part_b);
        v3_scale(&part_c, &along, c3);
        v3_add(&sum, &sum1, &part_c);
        v3_scale(&step, &sum, 1.0f / ramp);
        v3_copy(&vel, &step);
        v3_copy(&pos, &origin);
        vel.x = vel.x * (rand_bell() * 0.1f + 1.0f);
        vel.y = vel.y * (rand_bell() * 0.1f + 1.0f);
        vel.z = vel.z * (rand_bell() * 0.1f + 1.0f);
        v3_add(&vel, &vel, &drift);
        rand_bell();
        particle_burst_add(burst, &pos, &vel, start, &col_a, rate, 0.0f, rand_bell() * 180.0f, 45.0f, 0);
    }
}
