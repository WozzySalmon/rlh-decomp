/* smoke_trail_emit 0x1c6fd0: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the shift goes
 * through its own three point pointers (q0 to q2), p0 to p2 taking them only after it, which puts count in s2 and
 * reuses s2 for &points[2]; the spline point is computed into vel and copied to pos; the three velocity products
 * and the two scaled sizes are locals stored after their rand_bell calls).
 * For smoke trail `handle` (below 32): the first call after smoke_trail_alloc only sets all four trail points to `position`. Later calls shift the points (p0 = p1, p1 = p2, p2 = position) and fill the segment since the last call with `count` particles along a quadratic B-spline of p0, p1, p2 (weights 0.5 (1 - t)^2, t - t^2 + 0.5, 0.5 t^2), t from 0 to 1 in steps of 1/count. Each particle gets a random bell-shaped size scale (1 + 0.5 r), a random velocity (three separate bell randoms, scaled by half the third float), a life spread of -life x (1 + 0.1 r), a random angle and spin, and the trail colour, which steps from the start colour towards the end colour by (end - start) / life per second as the particles go (verified from the words; names and roles inferred). */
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
    SmokeTrailPoint *p, *p0, *p1, *p2;
    SmokeTrailPoint *q0, *q1, *q2;   /* the shift's own three point addresses, separate from p0 to p2 (verified) */
    float fcount, step, t, w0, w1, w2, size_now, grow, neg_life, scale, life_spread, angle, spin;
    float vx, vy, vz, size_arg, rate;
    int i;

    if ((unsigned int)handle >= 32)
        return;
    trail = &smoke_trails[handle];
    if (trail->fresh) {
        trail->fresh = 0;
        p = &trail->points[0];
        for (i = 3; i >= 0; i--) {
            p->pos.x = position->x;
            p->pos.y = position->y;
            p->pos.z = position->z;
            p++;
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
    /* The shift through its own pointers, then p0 to p2 for the loop: the original computes these three
       addresses into temporaries for the shift and copies them into saved registers after it (verified: the
       addiu into v0/v1/a0, then daddu s3/s4/s2 once the shift is done), which is also why count, whose last
       use is the (float) conversion just above, and &points[2] share s2. */
    q0 = &trail->points[0];
    q1 = &trail->points[1];
    q2 = &trail->points[2];
    q0->pos.x = q1->pos.x;
    q0->pos.y = q1->pos.y;
    q0->pos.z = q1->pos.z;
    q1->pos.x = q2->pos.x;
    q1->pos.y = q2->pos.y;
    q1->pos.z = q2->pos.z;
    q2->pos.x = position->x;
    q2->pos.y = position->y;
    q2->pos.z = position->z;
    p0 = q0;
    p1 = q1;
    p2 = q2;
    rates = colour;
    colour = *(Vec4f *)trail->colour_start;
    size_now = size;
    grow = spread * step;
    t = 0.0f;
    do {
        p0 = &trail->points[0];
        p1 = &trail->points[1];
        p2 = &trail->points[2];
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
        /* the spline point goes into vel first and pos takes it from there: the original's two store groups
           (pos at +0x20, +0x28, +0x24 then vel at +0x30, +0x34, and vel.z in the rand_bell's delay slot) come
           out in that order only this way round (verified) */
        vel.pos.x = sum.pos.x + term2.pos.x;
        vel.pos.y = sum.pos.y + term2.pos.y;
        vel.pos.z = sum.pos.z + term2.pos.z;
        pos.pos.x = vel.pos.x;
        pos.pos.y = vel.pos.y;
        pos.pos.z = vel.pos.z;
        scale = rand_bell() * 0.5f + 1.0f;
        vx = spread * 0.5f * rand_bell();
        vy = spread * 0.5f * rand_bell();
        vz = spread * 0.5f * rand_bell();
        /* the two scaled sizes the emit takes, as locals: the original computes them here, above the later
           rand_bell calls, not at the call site (verified) */
        size_arg = size_now * scale;
        rate = spread * scale;
        vel.pos.x = vx;
        vel.pos.y = vy;
        vel.pos.z = vz;
        life_spread = neg_life * (rand_bell() * 0.1f + 1.0f);
        angle = rand_float_range(-360.0f, 360.0f);
        spin = rand_bell() * 30.0f;
        particle_burst_add(trail->burst, &pos.pos, &vel.pos, size_arg, &colour, rate, life_spread, angle, spin, 0);
        size_now = size_now + grow;
        colour.v[0] = colour.v[0] + rates.v[0] * step;
        colour.v[1] = colour.v[1] + rates.v[1] * step;
        colour.v[2] = colour.v[2] + rates.v[2] * step;
        colour.v[3] = colour.v[3] + rates.v[3] * step;
        t = t + 1.0f / fcount;
    } while (t <= 1.0f);
}
