/* collision_line_clear 0x1a7a30: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Whether nothing on the collision hull blocks the line a -> b (verified). */
#include "collision.h"

int collision_line_clear(RwV3d *a, RwV3d *b)
{
    LineIntersection line;

    line_hit_seen = 0;
    line.type = 1;
    line.start = *a;
    line.end = *b;
    rw_world_line_intersect(collision_world, &line, line_clear_hit_cb, 0);
    return line_hit_seen == 0;
}

/* line_nearest_hit_cb 0x1a7ab0 (no export entry: in collision_line_clear's range): a line-test callback that
 * keeps the smaller distance in *data; returns the triangle, so the walk goes on (verified from the words). */
void *line_nearest_hit_cb(void *intersection, void *sector, void *triangle, float distance, void *data)
{
    if (distance < *(float *)data)
        *(float *)data = distance;
    return triangle;
}
