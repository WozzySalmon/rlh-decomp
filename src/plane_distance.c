/* plane_distance 0x1b5bf0: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * The signed distance of a point from a plane
 * (normal . point + offset). */
#include "maths.h"

float plane_distance(RwV3d *normal, RwV3d *point, float offset)
{
    return normal->x * point->x + normal->y * point->y + normal->z * point->z + offset;
}
