/* explosion_puff_cloud_start 0x1d5228: starts an explosion's puff cloud: a particle burst of 2 x count puffs, the
 * first at the explosion's point, the rest along random directions; the colour fades from colour A to colour B
 * over the ramp. */
#include "explosion.h"
#include "burst.h"
#include "maths.h"
#include "platform.h"
#include "rand.h"

void explosion_puff_cloud_start(float size, Actor *actor, int count)
{
    ExplosionData *e = EXPLOSION(actor);
    RwV3d *at;
    RwV3d origin, zero, pos, vel;
    Vec4f col_a, col_b, rates;
    float ramp = e->ramp;
    float start0 = 0.0f, rate0 = 0.0f;
    int burst, i;

    if (actor->attach)
        at = actor_target_position(actor->attach);
    else
        at = &actor->pos;
    count = count << 1;
    col_a.v[0] = (float)e->colour_a[0];
    col_a.v[1] = (float)e->colour_a[1];
    col_a.v[2] = (float)e->colour_a[2];
    col_a.v[3] = (float)e->colour_a[3];
    col_b.v[0] = (float)e->colour_b[0];
    col_b.v[1] = (float)e->colour_b[1];
    col_b.v[2] = (float)e->colour_b[2];
    col_b.v[3] = (float)e->colour_b[3];
    origin.x = at->x;
    origin.y = at->y;
    origin.z = at->z;
    rates.v[0] = (col_b.v[0] - col_a.v[0]) / ramp;
    rates.v[1] = (col_b.v[1] - col_a.v[1]) / ramp;
    rates.v[2] = (col_b.v[2] - col_a.v[2]) / ramp;
    rates.v[3] = (col_b.v[3] - col_a.v[3]) / ramp;
    zero.x = 0.0f; zero.y = 0.0f; zero.z = 0.0f;
    burst = particle_burst_alloc(count, &zero, 0.0f, &rates, e->life, 0.0f, 0.5f, 0.0f);
    e->burst = burst;
    for (i = 0; i < count; i++) {
        float s = size * (rand_bell() * 0.1f + 1.0f);
        float start = s * 0.1f;
        float rate = (s - start) / ramp;

        if (i == 0) {
            start0 = start;
            rate0 = rate;
            pos = origin;
            vel = zero;
        } else {
            int first = rand_angle();
            int second = rand_angle();
            float cx = cos_table[second & TURN_MASK] * sin_table[first & TURN_MASK];
            float cy = sin_table[second & TURN_MASK] * sin_table[first & TURN_MASK];
            float cz = cos_table[first & TURN_MASK];
            float d = (start + start0) * 0.5f;
            float v = (rate + rate0) * 0.5f;

            vel.x = v * cx;
            vel.y = v * cy;
            vel.z = v * cz;
            pos.x = origin.x + d * cx;
            pos.y = origin.y + d * cy;
            pos.z = origin.z + d * cz;
            vel.x = vel.x * (rand_bell() * 0.1f + 1.0f);
            vel.y = vel.y * (rand_bell() * 0.1f + 1.0f);
            vel.z = vel.z * (rand_bell() * 0.1f + 1.0f);
        }
        vel.x = vel.x + e->drift.x;
        vel.y = vel.y + e->drift.y;
        vel.z = vel.z + e->drift.z;
        particle_burst_add(burst, &pos, &vel, start, &col_a, rate, 0.0f, 0.0f, 0.0f, 0);
    }
}
