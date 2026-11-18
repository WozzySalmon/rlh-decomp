/* collision_line_hits_world 0x1a2af0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since both
 * endpoints are copied through one RwV3d temporary (ldl/ldr via the stack twice) and hit is cleared in the call's
 * delay slot).
 * Whether the line from -> to meets anything in the given world (a callback sets the flag on the first
 * triangle). The export's range runs 14 words further, from +0x98: line_steep_hit_cb, which another file
 * owns. */
#include "collision.h"

int collision_line_hits_world(void *world, RwV3d *from, RwV3d *to)
{
    LineIntersection line;
    RwV3d tmp;
    int hit;

    line.type = 1;
    line.start = tmp = *from;
    line.end = tmp = *to;
    hit = 0;
    rw_world_line_intersect(world, &line, line_any_hit_cb, &hit);
    return hit;
}

/* line_steep_hit_cb 0x1a2b88 (no export entry: in collision_line_hits_world's range): a line-test callback: a
 * steep triangle (its vector's y below 0.99) stores the distance in *data and stops the walk; any other lets it
 * go on (verified from the words). */
void *line_steep_hit_cb(void *intersection, void *sector, void *triangle, float distance, void *data)
{
    if (((WorldTriangle *)triangle)->normal.y < 0.99f) {
        *(float *)data = distance;
        return 0;
    }
    return triangle;
}
