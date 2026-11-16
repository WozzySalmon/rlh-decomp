/* particle_trail_alloc 0x1c3d78: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the rates
 * are built in a zeroed Vec4f (memset 16) that is copied to the rates argument and then reused, zeroed, as the
 * position).
 * Allocates a burst of `count` particles
 * (particle_burst_alloc) whose colour steps are the colour range's end minus
 * its start, per second of `life`; the position is zero, size_rate and life
 * are passed on, and the third float is 0.5. Returns the slot. */
#include "ammo.h"
#include "burst.h"

int particle_trail_alloc(int count, float life, float size_rate)
{
    Vec4f rates;
    Vec4f tmp;

    memset(&tmp, 0, 16);
    tmp.v[0] = (particle_colour_range_b[0] - particle_colour_range_a[0]) / life;
    tmp.v[1] = (particle_colour_range_b[1] - particle_colour_range_a[1]) / life;
    tmp.v[2] = (particle_colour_range_b[2] - particle_colour_range_a[2]) / life;
    tmp.v[3] = (particle_colour_range_b[3] - particle_colour_range_a[3]) / life;
    rates = tmp;
    ((RwV3d *)&tmp)->x = 0.0f;
    ((RwV3d *)&tmp)->y = 0.0f;
    ((RwV3d *)&tmp)->z = 0.0f;
    return particle_burst_alloc(count, (RwV3d *)&tmp, &rates, size_rate, life, ((RwV3d *)&tmp)->x, 0.5f, ((RwV3d *)&tmp)->x);
}
