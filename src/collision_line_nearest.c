/* collision_line_nearest 0x1a7ad0: traces the line from -> to through `world`; writes the nearest hit's fraction
 * to *out (32768 when none) and returns whether anything was hit (verified). */
#include "collision.h"

int collision_line_nearest(void *world, RwV3d *from, RwV3d *to, float *out)
{
    LineIntersection line;

    line.type = 1;
    line.start = *from;
    line.end = *to;
    *out = 32768.0f;
    rw_world_line_intersect(world, &line, line_nearest_hit_cb, out);
    return *out < 32768.0f;
}
