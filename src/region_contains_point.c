/* region_contains_point 0x193348: UNCHECKED (match_check.py: NO MATCH, 31 words differ, ours 36 words, original
 * 35; the point is copied from a0 to a2 at the start and read through a2 where the original reads it through a0
 * and loads x and z for the call after the region's arguments (one word shorter; locals for x, y or z and an index
 * form don't change it); 2026-11-20: was a forced match, its register pin dropped by the owner's rule of
 * 2026-11-19). The forced match's notes: x is pinned to the call's first float argument register (a nudge) so it
 * loads before the pointer argument takes a0.
 * Whether the body at `point` (feet) with
 * `height` is inside region `index`: its height span meets the region's
 * (one unit of slack below) and (x, z) is inside the polygon (verified). */
#include "path.h"

int region_contains_point(float height, RwV3d *point, int index)
{
    Region *region = &region_table[index];

    if ((float)region->max_y < point->y - 1.0f)
        return 0;
    if (point->y + height < (float)region->min_y)
        return 0;
    return region_point_in_polygon(region->points, region->point_count, point->x, point->z);
}
