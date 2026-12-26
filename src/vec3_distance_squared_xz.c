/* vec3_distance_squared_xz 0x1b9680: (a.x - b.x)^2 + (a.z - b.z)^2. */
#include "camera_scene.h"

float vec3_distance_squared_xz(RwV3d *a, RwV3d *b)
{
    float dz;
    float dx = a->x - b->x;

    dz = a->z - b->z;   /* nudge: after dx, for the original's order */
    return dx * dx + dz * dz;
}
