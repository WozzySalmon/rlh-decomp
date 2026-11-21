/* region_contains_point 0x193348: UNCHECKED (match_check.py: NO MATCH, 10 words differ, ours 36 words, original
 * 35; both height tests now branch to the one shared exit with 0 in the delay slot, as the original's do, but the
 * result is kept in a1 and copied to v0 where the original calls straight into v0; 12 -> 10 on 2026-11-21).
 * Whether the body at `point` (feet) with
 * `height` is inside region `index`: its height span meets the region's
 * (one unit of slack below) and (x, z) is inside the polygon (verified). */
#include "path.h"

int region_contains_point(float height, RwV3d *point, int index)
{
    Region *region = &region_table[index];
    float z;
    int r = 0;

    if (!((float)region->max_y < point->y - 1.0f)) {
        z = point->z;
        if (!(point->y + height < (float)region->min_y))
            r = region_point_in_polygon(region->points, region->point_count, point->x, z);
    }
    return r;
}
