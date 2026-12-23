/* explosion_puff_cloud_start 0x1d5228: starts an explosion's puff cloud: a particle burst of 2 x count puffs, the first at the explosion's point, the rest along random directions; the colour fades from colour A to colour B over the ramp. */
#include "explosion.h"
#include "burst.h"
#include "maths.h"
#include "platform.h"
#include "rand.h"

void explosion_puff_cloud_start(float size, Actor *actor, int count)
{
    ExplosionData *e = EXPLOSION(actor);
    RwV3d *at;
    RwV3d origin, zero, drift;
    Vec4f col_a, col_b, rates;
    RwV3d dir, pos, vel, vel0, off;
    unsigned int ca, cb;
    float ramp;
    float half;
    float start0, rate0;
    int burst, i, n;

    if (actor->attach)
        at = actor_target_position(actor->attach);
    else
        at = &actor->pos;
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
    origin.x = at->x;
    origin.y = at->y;
    origin.z = at->z;
    ramp = e->ramp;
    rates.v[0] = (col_b.v[0] - col_a.v[0]) / ramp;
    rates.v[1] = (col_b.v[1] - col_a.v[1]) / ramp;
    rates.v[2] = (col_b.v[2] - col_a.v[2]) / ramp;
    rates.v[3] = (col_b.v[3] - col_a.v[3]) / ramp;
    drift.x = e->drift.x;
    drift.y = e->drift.y;
    drift.z = e->drift.z;
    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    n = count << 1;
    half = 0.5f;
    burst = particle_burst_alloc(n, &zero, &rates, zero.x, e->life, zero.x, half, zero.x);
    e->burst = burst;
    for (i = 0; i < n; i++) {
        float s = size * (rand_bell() * 0.1f + 1.0f);
        float start = s * 0.1f;
        float rate = (s - start) / ramp;

        if (i == 0) {
            start0 = start;
            rate0 = rate;
            pos.x = origin.x;
            pos.y = origin.y;
            pos.z = origin.z;
            vel.x = zero.x;
            vel.y = zero.y;
            vel.z = zero.z;
        } else {
            int a = rand_angle();
            int b = rand_angle();
            float d = (start + start0) * half;
            float v = (rate + rate0) * half;

            dir.x = cos_table[b & TURN_MASK] * sin_table[a & TURN_MASK];
            dir.y = sin_table[b & TURN_MASK] * sin_table[a & TURN_MASK];
            dir.z = cos_table[a & TURN_MASK];
            vel0.x = v * dir.x;
            vel0.y = v * dir.y;
            vel0.z = v * dir.z;
            off.x = d * dir.x;
            off.y = d * dir.y;
            off.z = d * dir.z;
            vel.x = vel0.x;
            vel.y = vel0.y;
            vel.z = vel0.z;
            pos.x = origin.x + off.x;
            pos.y = origin.y + off.y;
            pos.z = origin.z + off.z;
            vel.x = vel.x * (rand_bell() * 0.1f + 1.0f);
            vel.y = vel.y * (rand_bell() * 0.1f + 1.0f);
            vel.z = vel.z * (rand_bell() * 0.1f + 1.0f);
        }
        vel.x = vel.x + drift.x;
        vel.y = vel.y + drift.y;
        vel.z = vel.z + drift.z;
        particle_burst_add(burst, &pos, &vel, start, &col_a, rate, 0.0f, 0.0f, 0.0f, 0);
    }
}
