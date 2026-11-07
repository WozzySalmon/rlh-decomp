/* beam_segment_param 0x12c5e0: where p falls along the segment a -> b in x and z (0 at a, 1 at b); 0 when the segment's squared length is under 1e-6 (verified arithmetic). */
#include "gameplay.h"
#include "system.h"

float beam_segment_param(RwV3d *a, RwV3d *b, RwV3d *p)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;
    float len2 = dx * dx + dz * dz;

    if ((double)len2 < 1e-6)
        return 0.0f;
    return (dx * (p->x - a->x) + dz * (p->z - a->z)) / len2;
}
