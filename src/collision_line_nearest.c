/* collision_line_nearest 0x1a7ad0: byte for byte the original's (match_check.py: MATCH, 2026-11-16, since the line
 * is built through one stack RwV3d temporary (line.start = tmp = *from), the original's two 12-byte copies, as the
 * sibling collision_line_hit_point has).
 * Traces the line from -> to through `world`; writes the nearest hit's fraction
 * to *out (32768 when none) and returns whether anything was hit (verified). */
#include "collision.h"

int collision_line_nearest(void *world, RwV3d *from, RwV3d *to, float *out)
{
    LineIntersection line;
    RwV3d tmp;

    line.type = 1;
    line.start = tmp = *from;
    line.end = tmp = *to;
    *out = 32768.0f;
    rw_world_line_intersect(world, &line, line_nearest_hit_cb, out);
    return *out < 32768.0f;
}
