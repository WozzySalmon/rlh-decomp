/* vec3_distance 0x1e1f60: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * The distance between two points. */
#include "maths.h"

float vec3_distance(RwV3d *a, RwV3d *b)
{
    float dx = a->x - b->x, dy = a->y - b->y, dz = a->z - b->z;

    return vu0_sqrt(dx * dx + dy * dy + dz * dz);
}
