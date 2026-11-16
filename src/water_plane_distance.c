/* water_plane_distance 0x1e22f8: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Signed distance of a point from a plane (normal . point + offset). */
#include "water.h"

float water_plane_distance(RwV3d *normal, RwV3d *point, float offset)
{
    return normal->x * point->x + normal->y * point->y + normal->z * point->z + offset;
}
