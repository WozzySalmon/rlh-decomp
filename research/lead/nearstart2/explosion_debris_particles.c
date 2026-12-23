/* explosion_debris_particles 0x1d5868: starts an explosion's debris. Allocates a particle burst of 2 * count particles (stored as the explosion's burst slot) whose colour steps from colour_a to colour_b over the ramp time, then adds each particle at the explosion's point, flung along a random direction built from two random unit vectors perpendicular to `direction` (scaled by size) and `direction` itself (scaled by speed), with bell-shaped jitter of 10% per axis, plus the explosion's drift (verified flow; roles inferred). */
#include "explosion.h"
#include "burst.h"
#include "maths.h"
#include "rand.h"

void explosion_debris_particles(Actor *actor, int count, RwV3d *direction, float size, float speed)
{
    ExplosionData *d = EXPLOSION(actor);
    RwV3d *at;
    RwV3d start, zero, drift;
    Vec4f colour, colour_b, rates;
    RwV3d basis_a, basis_b, along, vel0, pos, vel, vel2, sum, p1, p2, q;
    unsigned int ca, cb;
    float half, ramp;
    int burst, i, n;

    at = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    n = count * 2;
    ca = *(unsigned int *)d->colour_a;
    cb = *(unsigned int *)d->colour_b;
    colour.v[0] = (float)d->colour_a[0];
    colour.v[1] = (float)d->colour_a[1];
    colour.v[2] = (float)(int)((ca & 0xff0000) >> 16);
    colour.v[3] = (float)(int)(ca >> 24);
    colour_b.v[0] = (float)d->colour_b[0];
    colour_b.v[1] = (float)d->colour_b[1];
    colour_b.v[2] = (float)(int)((cb & 0xff0000) >> 16);
    colour_b.v[3] = (float)(int)(cb >> 24);
    start.x = at->x;
    start.y = at->y;
    start.z = at->z;
    ramp = d->ramp;
    rates.v[0] = (colour_b.v[0] - colour.v[0]) / ramp;
    rates.v[1] = (colour_b.v[1] - colour.v[1]) / ramp;
    rates.v[2] = (colour_b.v[2] - colour.v[2]) / ramp;
    rates.v[3] = (colour_b.v[3] - colour.v[3]) / ramp;
    drift.x = d->drift.x;
    drift.y = d->drift.y;
    drift.z = d->drift.z;
    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    half = 0.5f;
    burst = particle_burst_alloc(n, &zero, &rates, zero.x, d->life, zero.x, half, zero.x);
    d->burst = burst;
    random_perpendicular_basis(direction, &basis_a, &basis_b);
    basis_a.x = basis_a.x * size;
    basis_a.y = basis_a.y * size;
    basis_a.z = basis_a.z * size;
    basis_b.x = basis_b.x * size;
    basis_b.y = basis_b.y * size;
    basis_b.z = basis_b.z * size;
    vel0.x = speed * direction->x;
    vel0.y = speed * direction->y;
    vel0.z = speed * direction->z;
    along.x = vel0.x;
    along.y = vel0.y;
    along.z = vel0.z;
    for (i = 0; i < n; i++) {
        float s, c1, c2, cb2, rate, inv;
        register float sb asm("$f1");   /* nudge: the original's sin_table[ang_b] lands in $f1 */
        register float ca asm("$f0");   /* nudge: the original's cos_table[ang_a] lands in $f0 */
        int ang_a, ang_b;

        s = size * (rand_bell() * 0.25f + 1.0f);
        half = s * 0.5f;
        rate = ((s - half) / ramp) * 0.5f;
        ang_a = rand_angle();
        ang_b = rand_angle();
        sb = sin_table[ang_b & TURN_MASK];
        ca = cos_table[ang_a & TURN_MASK];
        c1 = sb * ca;
        c2 = sb * sin_table[ang_a & TURN_MASK];
        cb2 = cos_table[ang_b & TURN_MASK];
        inv = 1.0f / ramp;
        p1.x = c1 * basis_a.x;
        p2.x = c2 * basis_b.x;
        p1.y = c1 * basis_a.y;
        p2.y = c2 * basis_b.y;
        p1.z = c1 * basis_a.z;
        p2.z = c2 * basis_b.z;
        q.x = cb2 * along.x;
        q.y = cb2 * along.y;
        q.z = cb2 * along.z;
        sum.x = p1.x + p2.x;
        sum.y = p1.y + p2.y;
        sum.z = p1.z + p2.z;
        vel0.x = sum.x + q.x;
        vel0.y = sum.y + q.y;
        vel0.z = sum.z + q.z;
        vel.x = inv * vel0.x;
        vel.y = inv * vel0.y;
        vel.z = inv * vel0.z;
        vel2.x = vel.x;
        vel2.y = vel.y;
        vel2.z = vel.z;
        pos.x = start.x;
        pos.y = start.y;
        pos.z = start.z;
        vel.x = vel.x * (rand_bell() * 0.1f + 1.0f);
        vel.y = vel.y * (rand_bell() * 0.1f + 1.0f);
        vel.z = vel.z * (rand_bell() * 0.1f + 1.0f);
        vel.x = vel.x + drift.x;
        vel.y = vel.y + drift.y;
        vel.z = vel.z + drift.z;
        rand_bell();
        particle_burst_add(burst, &pos, &vel, half, &colour, rate, 0.0f, rand_bell() * 180.0f, 45.0f, 0);
    }
}
