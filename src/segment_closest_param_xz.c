/* segment_closest_param_xz 0x197500: where point p falls along the segment a -> b in x and z (0 at a, 1 at b); 0 when the segment is shorter than 1e-6 squared (inferred meaning, verified arithmetic). */
#include "path.h"
#include "system.h"

float segment_closest_param_xz(RwV3d *a, RwV3d *b, RwV3d *p)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;
    float len2 = dx * dx + dz * dz;

    if ((double)len2 < 1e-6)
        return 0.0f;
    return (dx * (p->x - a->x) + dz * (p->z - a->z)) / len2;
}
