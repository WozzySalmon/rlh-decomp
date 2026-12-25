/* explosion_debris_particles 0x1d5868: byte for byte the original's (match_check.py: MATCH, 2026-11-24, origin,
 * zero and drift set before the colour unpack, literal 0.5f).
 * Starts an explosion's debris. Allocates a particle burst of 2 * count
 * particles (stored as the explosion's burst slot) whose colour steps from colour_a to colour_b over the ramp
 * time, then adds each particle at the explosion's point, flung along a random direction built from two random
 * unit vectors perpendicular to `direction` (scaled by size) and `direction` itself (scaled by speed), with
 * bell-shaped jitter of 10% per axis, plus the explosion's drift (verified flow; roles inferred). */
#include "explosion.h"
#include "burst.h"
#include "maths.h"
#include "rand.h"

void explosion_debris_particles(Actor *actor, int count, RwV3d *direction, float size, float speed)
{
    ExplosionData *e = EXPLOSION(actor);
    RwV3d *at;
    RwV3d origin, zero, drift;
    Vec4f col_a, col_b, rates;
    RwV3d basis_a, basis_b, along, sum, pos, vel, step, sum1, part_a, part_b, part_c;
    float ramp;
    unsigned int ca, cb;
    int burst, i, total;

    if (actor->attach)
        at = actor_target_position(actor->attach);
    else
        at = &actor->pos;
    total = count * 2;
    copy_vec3(&origin, at);
    set_vec3(&zero, 0.0f, 0.0f, 0.0f);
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
    burst = particle_burst_alloc(total, &zero, 0.0f, &rates, e->life, 0.0f, 0.5f, 0.0f);
    e->burst = burst;
    random_perpendicular_basis(direction, &basis_a, &basis_b);
    basis_a.x = basis_a.x * size;
    basis_a.y = basis_a.y * size;
    basis_a.z = basis_a.z * size;
    basis_b.x = basis_b.x * size;
    basis_b.y = basis_b.y * size;
    basis_b.z = basis_b.z * size;
    times_vec3_each(&sum, direction, speed);
    copy_vec3(&along, &sum);
    for (i = 0; i < total; i++) {
        float s = size * (rand_bell() * 0.25f + 1.0f);
        float start = s * 0.5f;
        float rate = ((s - start) / ramp) * 0.5f;
        int first = rand_angle();
        int second = rand_angle();
        float c1 = sin_table[second & 0x7ff] * cos_table[first & 0x7ff];
        float c2 = sin_table[second & 0x7ff] * sin_table[first & 0x7ff];
        float c3 = cos_table[second & 0x7ff];

        times_vec3_each(&part_a, &basis_a, c1);
        times_vec3_each(&part_b, &basis_b, c2);
        add_vec3_each(&sum1, &part_a, &part_b);
        times_vec3_each(&part_c, &along, c3);
        add_vec3_each(&sum, &sum1, &part_c);
        times_vec3_each(&step, &sum, 1.0f / ramp);
        copy_vec3(&vel, &step);
        copy_vec3(&pos, &origin);
        vel.x = vel.x * (rand_bell() * 0.1f + 1.0f);
        vel.y = vel.y * (rand_bell() * 0.1f + 1.0f);
        vel.z = vel.z * (rand_bell() * 0.1f + 1.0f);
        add_vec3_each(&vel, &vel, &drift);
        rand_bell();
        particle_burst_add(burst, &pos, &vel, start, &col_a, rate, 0.0f, rand_bell() * 180.0f, 45.0f, 0);
    }
}
