/* particle_set_colour_range 0x1c36f8: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Stores the two colours (bytes r, g,
 * b, a) as floats, each in b, g, r, a order, as the range particle trails
 * fade between. */
#include "ammo.h"

void particle_set_colour_range(unsigned char *a, unsigned char *b)
{
    particle_colour_range_a[0] = a[2];
    particle_colour_range_a[1] = a[1];
    particle_colour_range_a[2] = a[0];
    particle_colour_range_a[3] = a[3];
    particle_colour_range_b[0] = b[2];
    particle_colour_range_b[1] = b[1];
    particle_colour_range_b[2] = b[0];
    particle_colour_range_b[3] = b[3];
}
