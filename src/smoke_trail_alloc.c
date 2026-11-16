/* smoke_trail_alloc 0x1c6da0: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * takes the next of the 32 smoke-trail slots (the counter wraps at 33, as the words do), starts a particle burst
 * of `count` particles for it (colour steps: the end colour minus the start, per `life`, byte order blue, green,
 * red, alpha; position zero; size rate `size_rate`; the extra floats 0, 0.5, 0) and stores the two colours as
 * floats; returns the slot (verified from the words; the float arguments' roles are inferred from
 * particle_trail_alloc). */
#include "ammo.h"
#include "burst.h"
#include "fx.h"
#include "system.h"

OWN(0x410588, int smoke_trail_next);   /* the next smoke-trail slot (gp-0x69e8; verified) */

int smoke_trail_alloc(int count, float life, float size_rate, unsigned char *colour_a, unsigned char *colour_b)
{
    Vec4f rates;
    Vec4f t;   /* the colour-step scratch, then reused as the zero position (the words use one stack slot for both) */
    SmokeTrail *trail;
    int slot;

    memset(&t, 0, sizeof(t));
    t.v[0] = (float)(colour_b[2] - colour_a[2]) / life;
    t.v[1] = (float)(colour_b[1] - colour_a[1]) / life;
    t.v[2] = (float)(colour_b[0] - colour_a[0]) / life;
    t.v[3] = (float)(colour_b[3] - colour_a[3]) / life;
    rates = t;
    slot = smoke_trail_next;
    trail = &smoke_trails[slot];
    t.v[0] = 0.0f;
    t.v[1] = 0.0f;
    t.v[2] = 0.0f;
    trail->burst = particle_burst_alloc(count, (RwV3d *)&t, &rates, size_rate, life, t.v[0], 0.5f, t.v[0]);
    trail->fresh = 1;
    trail->colour_start[0] = colour_a[2];
    trail->colour_start[1] = colour_a[1];
    trail->colour_start[2] = colour_a[0];
    trail->colour_start[3] = colour_a[3];
    trail->colour_end[0] = colour_b[2];
    trail->colour_end[1] = colour_b[1];
    trail->colour_end[2] = colour_b[0];
    trail->colour_end[3] = colour_b[3];
    smoke_trail_next++;
    if (smoke_trail_next >= 33)
        smoke_trail_next = 0;
    return slot;
}
