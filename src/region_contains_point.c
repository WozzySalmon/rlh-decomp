/* region_contains_point 0x193348: Whether the body at `point` (feet) with `height` is inside region `index`: its
 * height span meets the region's (one unit of slack below) and (x, z) is inside the polygon (verified).
 * Written this way to match: it is plain early returns. */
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
