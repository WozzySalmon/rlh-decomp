/* water_plane_distance 0x1e22f8: signed distance of a point from a plane (normal . point + offset). */
#include "water.h"

float water_plane_distance(RwV3d *normal, RwV3d *point, float offset)
{
    return normal->x * point->x + normal->y * point->y + normal->z * point->z + offset;
}
