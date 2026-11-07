/* particle_trail_alloc 0x1c3d78: allocates a burst of `count` particles
 * (particle_burst_alloc) whose colour steps are the colour range's end minus
 * its start, per second of `life`; the position is zero, size_rate and life
 * are passed on, and the third float is 0.5. Returns the slot. */
#include "ammo.h"
#include "burst.h"

int particle_trail_alloc(int count, float life, float size_rate)
{
    Vec4f rates;
    RwV3d zero;

    rates.v[0] = (particle_colour_range_b[0] - particle_colour_range_a[0]) / life;
    rates.v[1] = (particle_colour_range_b[1] - particle_colour_range_a[1]) / life;
    rates.v[2] = (particle_colour_range_b[2] - particle_colour_range_a[2]) / life;
    rates.v[3] = (particle_colour_range_b[3] - particle_colour_range_a[3]) / life;
    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    return particle_burst_alloc(count, &zero, &rates, size_rate, life, 0.0f, 0.5f, 0.0f);
}
