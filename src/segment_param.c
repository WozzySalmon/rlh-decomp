/* segment_param 0x1e2680: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Where p projects along the segment a -> b, 0 at a and 1 at b; 0 when the segment is shorter than 1e-3 (length
 * squared under 1e-6). */
#include "water.h"

float segment_param(RwV3d *a, RwV3d *b, RwV3d *p)
{
    float dx = b->x - a->x, dy = b->y - a->y, dz = b->z - a->z;
    float len2 = dx * dx + dy * dy + dz * dz;

    if ((double)len2 < 1e-6)
        return 0.0f;
    return ((p->x - a->x) * dx + (p->y - a->y) * dy + (p->z - a->z) * dz) / len2;
}
