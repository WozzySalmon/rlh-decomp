/* vec3_angle_between 0x1b72d8: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * The angle in radians between two unit
 * vectors: acos of their dot product, pi when it is below -1, 0 above 1. */
#include "system.h"

float vec3_angle_between(RwV3d *a, RwV3d *b)
{
    float dot = a->x * b->x + a->y * b->y + a->z * b->z;

    if (dot < -1.0f)
        return 3.1415927f;
    if (1.0f < dot)
        return 0.0f;
    return acosf(dot);
}
