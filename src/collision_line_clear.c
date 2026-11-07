/* collision_line_clear 0x1a7a30: whether nothing on the collision hull blocks the line a -> b (verified). */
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
