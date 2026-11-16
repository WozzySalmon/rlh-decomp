/* segment_closest_param_xz 0x197500: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the
 * products are written point-offset first: (p->x - a->x) * dx + (p->z - a->z) * dz).
 * Where point p falls along the segment a -> b in x and z (0 at a, 1 at b); 0 when the segment is shorter than
 * 1e-6 squared (inferred meaning, verified arithmetic). */
#include "path.h"
#include "system.h"

float segment_closest_param_xz(RwV3d *a, RwV3d *b, RwV3d *p)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;
    float len2 = dx * dx + dz * dz;

    if ((double)len2 < 1e-6)
        return 0.0f;
    /* nudge: the operands of each product are in the original's order (the point's offset first); a product is the same either way round */
    return ((p->x - a->x) * dx + (p->z - a->z) * dz) / len2;
}
