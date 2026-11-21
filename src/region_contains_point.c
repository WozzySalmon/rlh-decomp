/* region_contains_point 0x193348: UNCHECKED (match_check.py: NO MATCH, 12 words differ, ours 36 words, original
 * 35; z is read after the first height test, which lets x and z and the region's arguments load in the original's
 * order, but the second height test comes out as bc1f and a following beq where the original has one bc1t).
 * Whether the body at `point` (feet) with
 * `height` is inside region `index`: its height span meets the region's
 * (one unit of slack below) and (x, z) is inside the polygon (verified). */
#include "path.h"

int region_contains_point(float height, RwV3d *point, int index)
{
    Region *region = &region_table[index];
    float z;

    if ((float)region->max_y < point->y - 1.0f)
        return 0;
    z = point->z;
    if (point->y + height < (float)region->min_y)
        return 0;
    return region_point_in_polygon(region->points, region->point_count, point->x, z);
}
