/* region_contains_point 0x193348: whether the body at `point` (feet) with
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
