/* world_segment_hit_test 0x1b70b8: byte for byte the original's (match_check.py: MATCH, 2026-11-16, since both
 * endpoints
 * are copied through one 12-byte temporary).
 * Traces the segment from -> to through a
 * RenderWare world, keeping the nearest hit (world_segment_hit_cb) in *hit;
 * on a hit hit->world is the world. Returns hit->hit. */
#include "collision.h"

int world_segment_hit_test(void *world, RwV3d *from, RwV3d *to, WorldSegmentHit *hit)
{
    LineIntersection line;
    RwV3d tmp;

    line.type = 1;
    /* Each endpoint goes through the one 12-byte temporary before it reaches
     * the line (verified: ldl/ldr to the temporary and from it to the line,
     * twice, the same stack slot both times). */
    line.start = tmp = *from;
    line.end = tmp = *to;
    hit->distance = 32768.0f;
    rw_world_line_intersect(world, &line, world_segment_hit_cb, hit);
    if (hit->hit)
        hit->world = world;
    return hit->hit;
}
