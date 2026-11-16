/* beam_segment_param 0x12c5e0: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the
 * threshold and the point are copied to locals and the products are point-offset first).
 * Where p falls along the segment a -> b in x and z (0 at a, 1 at b); 0 when the segment's squared length is under
 * 1e-6 (verified arithmetic). */
#include "gameplay.h"
#include "system.h"

float beam_segment_param(RwV3d *a, RwV3d *b, RwV3d *p)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;
    float len2 = dx * dx + dz * dz;

    /* nudge: the threshold and the point's z are copied into locals first, and each product has the point's
       offset first; the original's code is in that order */
    double threshold = 1e-6;
    RwV3d *point = p;

    if ((double)len2 < threshold)
        return 0.0f;
    return ((p->x - a->x) * dx + (point->z - a->z) * dz) / len2;
}
