/* segment_param_xz 0x1d3758: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Where a point projects along the segment start -> end in the XZ plane, as a fraction (0 to 1 on the segment; 0
 * when the segment's squared length is under 1e-6) (verified from the words). */
#include "lightning.h"
#include "system.h"

float segment_param_xz(RwV3d *start, RwV3d *end, RwV3d *point)
{
    float sx = start->x;
    float sz = start->z;
    float dx = end->x - sx;
    float dz = end->z - sz;
    float len2 = dx * dx + dz * dz;

    if (dpcmp(fptodp(len2), 1e-6) < 0)
        return 0.0f;
    return ((point->x - sx) * dx + (point->z - sz) * dz) / len2;
}
