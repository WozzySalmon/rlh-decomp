/* vec3_distance_squared_xz 0x1b9680: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the
 * change decomp-permuter found (2026-11-13; research/permuter/tries/vec3_distance_squared_xz.c)).
 * (a.x - b.x)^2 + (a.z - b.z)^2. */
#include "camera_scene.h"

float vec3_distance_squared_xz(RwV3d *a, RwV3d *b)
{
    float dz;
    float dx = a->x - b->x;

    dz = a->z - b->z;   /* nudge: after dx, for the original's order */
    return dx * dx + dz * dz;
}
