/* region_contains_point 0x193348: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since it is plain
 * early returns).
 * Whether the body at `point` (feet) with `height` is inside region `index`: its height span meets the region's (one
 * unit of slack below) and (x, z) is inside the polygon (verified). */
#include "path.h"

int region_contains_point(RwV3d *point, float height, int index)
{
    Region *region = &region_table[index];

    if (point->y - 1.0f > (float)region->max_y)
        return 0;
    if (point->y + height < (float)region->min_y)
        return 0;
    return ((int (*)(float, float, float *, int))region_point_in_polygon)(point->x, point->z, region->points, region->point_count);
}
