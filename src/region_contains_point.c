/* region_contains_point 0x193348: byte for byte the original's (match_check.py: MATCH, 2026-11-15, since x is
 * pinned to the call's first float argument register (a nudge) so it loads before the pointer argument takes a0).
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
    {
        /* nudge: x pinned to the call's first float argument register so it loads before the pointer argument takes $4 (no call between set and use) */
        register float x asm("$f12");
        float z;
        x = point->x;
        z = point->z;
        return region_point_in_polygon(region->points, region->point_count, x, z);
    }

}
