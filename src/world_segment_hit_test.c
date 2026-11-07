/* world_segment_hit_test 0x1b70b8: traces the segment from -> to through a
 * RenderWare world, keeping the nearest hit (world_segment_hit_cb) in *hit;
 * on a hit hit->world is the world. Returns hit->hit. */
#include "collision.h"

int world_segment_hit_test(void *world, RwV3d *from, RwV3d *to, WorldSegmentHit *hit)
{
    LineIntersection line;

    line.type = 1;
    line.start = *from;
    line.end = *to;
    hit->distance = 32768.0f;
    rw_world_line_intersect(world, &line, world_segment_hit_cb, hit);
    if (hit->hit)
        hit->world = world;
    return hit->hit;
}
