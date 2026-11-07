/* collision_line_hits_world 0x1a2af0: whether the line from -> to meets anything in the given world (a callback sets the flag on the first triangle). */
#include "collision.h"

int collision_line_hits_world(void *world, RwV3d *from, RwV3d *to)
{
    LineIntersection line;
    int hit = 0;

    line.type = 1;
    line.start = *from;
    line.end = *to;
    rw_world_line_intersect(world, &line, (LineHitCallback)line_any_hit_cb, &hit);
    return hit;
}
