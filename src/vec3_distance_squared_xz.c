/* vec3_distance_squared_xz 0x1b9680: (a.x - b.x)^2 + (a.z - b.z)^2. */
#include "camera_scene.h"

float vec3_distance_squared_xz(RwV3d *a, RwV3d *b)
{
    float dz = a->z - b->z;
    float dx = a->x - b->x;

    return dx * dx + dz * dz;
}
