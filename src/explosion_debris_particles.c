/* explosion_debris_particles 0x1d5868: starts an explosion's debris. Allocates a particle burst of 2 * count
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
    ExplosionData *d = EXPLOSION(actor);
    RwV3d *at, zero, start, pos, basis_a, basis_b, along, vel;
    Vec4f rates, colour;
    float ca[4], cb[4], ramp;
    int burst, i, n;

    at = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    n = count * 2;
    ca[0] = (float)d->colour_a[0];
    ca[1] = (float)d->colour_a[1];
    ca[2] = (float)d->colour_a[2];
    ca[3] = (float)d->colour_a[3];
    cb[0] = (float)d->colour_b[0];
    cb[1] = (float)d->colour_b[1];
    cb[2] = (float)d->colour_b[2];
    cb[3] = (float)d->colour_b[3];
    start.x = at->x;
    start.y = at->y;
    start.z = at->z;
    ramp = d->ramp;
    rates.v[0] = (cb[0] - ca[0]) / ramp;
    rates.v[1] = (cb[1] - ca[1]) / ramp;
    rates.v[2] = (cb[2] - ca[2]) / ramp;
    rates.v[3] = (cb[3] - ca[3]) / ramp;
    colour.v[0] = ca[0];
    colour.v[1] = ca[1];
    colour.v[2] = ca[2];
    colour.v[3] = ca[3];
    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    burst = particle_burst_alloc(n, &zero, &rates, 0.0f, d->life, 0.0f, 0.5f, 0.0f);
    d->burst = burst;
    random_perpendicular_basis(direction, &basis_a, &basis_b);
    along.x = speed * direction->x;
    along.y = speed * direction->y;
    along.z = speed * direction->z;
    basis_a.x = basis_a.x * size;
    basis_a.y = basis_a.y * size;
    basis_a.z = basis_a.z * size;
    basis_b.x = basis_b.x * size;
    basis_b.y = basis_b.y * size;
    basis_b.z = basis_b.z * size;
    for (i = 0; i < n; i++) {
        float s, half, rate, c1, c2, inv, x, y, z, sb, cb2;
        int ang_a, ang_b;

        s = size * (rand_bell() * 0.25f + 1.0f);
        half = s * 0.5f;
        rate = ((s - half) / ramp) * 0.5f;
        ang_a = rand_angle();
        ang_b = rand_angle();
        sb = sin_table[ang_b & 0x7ff];
        c1 = sb * cos_table[ang_a & 0x7ff];
        c2 = sb * sin_table[ang_a & 0x7ff];
        cb2 = cos_table[ang_b & 0x7ff];
        inv = 1.0f / ramp;
        x = (c1 * basis_a.x + c2 * basis_b.x) + cb2 * along.x;
        z = (c1 * basis_a.z + c2 * basis_b.z) + cb2 * along.z;
        y = (c1 * basis_a.y + c2 * basis_b.y) + cb2 * along.y;
        vel.x = inv * x;
        vel.y = inv * y;
        vel.z = inv * z;
        pos = start;
        vel.x = vel.x * (rand_bell() * 0.1f + 1.0f);
        vel.y = vel.y * (rand_bell() * 0.1f + 1.0f);
        z = vel.z * (rand_bell() * 0.1f + 1.0f);
        vel.x = vel.x + d->drift.x;
        vel.y = vel.y + d->drift.y;
        vel.z = z + d->drift.z;
        rand_bell();
        particle_burst_add(burst, &pos, &vel, half, &colour, rate, 0.0f, rand_bell() * 180.0f, 45.0f, 0);
    }
}
