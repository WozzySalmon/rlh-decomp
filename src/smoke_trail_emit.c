/* smoke_trail_emit 0x1c6fd0: UNCHECKED (match_check.py: NO MATCH, 250 words differ, ours 279 words, original 278; the same operations in the same order, but the original keeps its pointers and constants in other registers (p0, p1, p2 in s3, s4, s2; the vectors' addresses in s5 to s7) and writes position and velocity as separate x, y, z copies, so the frame is 384 bytes against ours 400 and every word after the prologue is shifted). for smoke trail `handle` (below 32): the first call after smoke_trail_alloc only sets all four trail points to `position`. Later calls shift the points (p0 = p1, p1 = p2, p2 = position) and fill the segment since the last call with `count` particles along a quadratic B-spline of p0, p1, p2 (weights 0.5 (1 - t)^2, t - t^2 + 0.5, 0.5 t^2), t from 0 to 1 in steps of 1/count. Each particle gets a random bell-shaped size scale (1 + 0.5 r), a random velocity (x, then y = z, scaled by half the third float), a life spread of -life x (1 + 0.1 r), a random angle and spin, and the trail colour, which steps from the start colour towards the end colour by (end - start) / life per second as the particles go (verified from the words; names and roles inferred). */
#include "ammo.h"
#include "burst.h"
#include "fx.h"
#include "rand.h"
#include "system.h"

void smoke_trail_emit(int handle, RwV3d *position, int count, float life, float size, float spread)
{
    Vec4f rates;
    Vec4f colour;
    SmokeTrailPoint pos;   /* the vectors are 16 bytes each on the stack in the original (verified: slots 16 apart) */
    SmokeTrailPoint vel;
    SmokeTrailPoint sum;
    SmokeTrailPoint term0;
    SmokeTrailPoint term1;
    SmokeTrailPoint term2;
    SmokeTrail *trail;
    SmokeTrailPoint *p0, *p1, *p2;
    float fcount, step, dt, t, w0, w1, w2, jitter, grow, neg_life, scale, life_spread, angle, spin;
    int i;

    if ((unsigned int)handle >= 32)
        return;
    trail = &smoke_trails[handle];
    if (trail->fresh) {
        trail->fresh = 0;
        for (i = 3; i >= 0; i--) {
            trail->points[i].pos.x = position->x;
            trail->points[i].pos.y = position->y;
            trail->points[i].pos.z = position->z;
        }
        return;
    }
    memset(&colour, 0, sizeof(colour));
    fcount = (float)count;
    step = 0.033333335f / fcount;
    colour.v[0] = (trail->colour_end[0] - trail->colour_start[0]) / life;
    colour.v[1] = (trail->colour_end[1] - trail->colour_start[1]) / life;
    colour.v[2] = (trail->colour_end[2] - trail->colour_start[2]) / life;
    colour.v[3] = (trail->colour_end[3] - trail->colour_start[3]) / life;
    neg_life = -life;
    p0 = &trail->points[0];
    p1 = &trail->points[1];
    p2 = &trail->points[2];
    p0->pos.x = p1->pos.x;
    p0->pos.y = p1->pos.y;
    p0->pos.z = p1->pos.z;
    p1->pos.x = p2->pos.x;
    p1->pos.y = p2->pos.y;
    p1->pos.z = p2->pos.z;
    p2->pos.x = position->x;
    p2->pos.y = position->y;
    p2->pos.z = position->z;
    rates = colour;
    colour = *(Vec4f *)trail->colour_start;
    jitter = spread * 0.5f;
    grow = spread * step;
    t = 0.0f;
    do {
        w2 = t * t * 0.5f;
        w0 = w2 - t + 0.5f;
        w1 = -t * t + t + 0.5f;
        term0.pos.x = w0 * p0->pos.x;
        term0.pos.y = w0 * p0->pos.y;
        term0.pos.z = w0 * p0->pos.z;
        term1.pos.x = w1 * p1->pos.x;
        term1.pos.y = w1 * p1->pos.y;
        term1.pos.z = w1 * p1->pos.z;
        term2.pos.x = w2 * p2->pos.x;
        term2.pos.y = w2 * p2->pos.y;
        term2.pos.z = w2 * p2->pos.z;
        sum.pos.x = term0.pos.x + term1.pos.x;
        sum.pos.y = term0.pos.y + term1.pos.y;
        sum.pos.z = term0.pos.z + term1.pos.z;
        pos.pos.x = sum.pos.x + term2.pos.x;
        pos.pos.y = sum.pos.y + term2.pos.y;
        pos.pos.z = sum.pos.z + term2.pos.z;
        vel = pos;
        scale = rand_bell() * 0.5f + 1.0f;
        vel.pos.x = jitter * rand_bell();
        vel.pos.y = jitter * rand_bell();
        vel.pos.z = vel.pos.y;
        life_spread = neg_life * (rand_bell() * 0.1f + 1.0f);
        angle = rand_float_range(-360.0f, 360.0f);
        spin = rand_bell() * 30.0f;
        particle_burst_add(trail->burst, &pos.pos, &vel.pos, &colour, 0, size * scale, spread * scale, life_spread, angle, spin);
        size = size + grow;
        colour.v[0] = colour.v[0] + rates.v[0] * step;
        colour.v[1] = colour.v[1] + rates.v[1] * step;
        colour.v[2] = colour.v[2] + rates.v[2] * step;
        colour.v[3] = colour.v[3] + rates.v[3] * step;
        t = t + 1.0f / fcount;
    } while (t <= 1.0f);
}
