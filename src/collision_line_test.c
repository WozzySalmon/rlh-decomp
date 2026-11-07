/* collision_line_test 0x1a37d0: casts the line from -> to through the collision hull; on a hit within the line (fraction <= 1) writes the hit point to *out when given and the fraction to *fraction when given, and returns 1 (verified). */
#include "collision.h"

int collision_line_test(RwV3d *from, RwV3d *to, RwV3d *out, float *fraction)
{
    LineIntersection line;
    float best;
    void *found;

    line.type = 1;
    line.start = *from;
    line.end = *to;
    best = 2.0f;
    found = rw_world_line_intersect(collision_world, &line, collision_min_hit_cb, &best);
    if (!found || !(best <= 1.0f))
        return 0;
    if (out) {
        float u = 1.0f - best;

        out->x = u * from->x + best * to->x;
        out->y = u * from->y + best * to->y;
        out->z = u * from->z + best * to->z;
    }
    if (fraction)
        *fraction = best;
    return 1;
}
