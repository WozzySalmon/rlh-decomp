/* collision_min_hit_cb 0x1a37b0: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * World line-intersect callback that keeps the smaller hit distance in *(float *)data and returns the triangle
 * (verified). */
#include "collision.h"

void *collision_min_hit_cb(void *intersection, void *sector, void *triangle, float distance, void *data)
{
    if (distance < *(float *)data)
        *(float *)data = distance;
    return triangle;
}
