/* water_cylinder_segment_hit 0x1e2510: the first crossing of the line from
 * `from` through `to` with the upright cylinder of radius `offset` about
 * `centre` (x and z only). The point (height by the same fraction) goes to
 * *hit; the result is 1 when the fraction is within 0..1. A line that
 * misses the cylinder puts water_no_hit_value in all of *hit and returns 0
 * (verified). */
#include "water.h"

int water_cylinder_segment_hit(RwV3d *from, RwV3d *to, RwV3d *centre, RwV3d *hit, float offset)
{
    float dx = to->x - from->x, dz = to->z - from->z;
    float ex = from->x - centre->x, ez = from->z - centre->z;
    float c, a4, b2, disc, root, t, a2, dy;

    c = ((centre->x * centre->x + centre->z * centre->z) + from->x * from->x) + from->z * from->z;
    c = c - 2.0f * (centre->x * from->x + centre->z * from->z);
    c = c - offset * offset;
    a2 = dx * dx + dz * dz;
    a4 = a2 * 4.0f;
    b2 = 2.0f * (dx * ex + dz * ez);
    disc = b2 * b2 - a4 * c;
    if (disc < 0.0f) {
        hit->x = water_no_hit_value;
        hit->z = water_no_hit_value;
        hit->y = water_no_hit_value;
        return 0;
    }
    root = vu0_sqrt(disc);
    dy = to->y - from->y;
    t = (-b2 - root) / (2.0f * a2);
    hit->x = from->x + t * dx;
    hit->y = from->y + t * dy;
    hit->z = from->z + t * dz;
    if (0.0f <= t && t <= 1.0f)
        return 1;
    return 0;
}
