/* water_plane_segment_hit 0x1e2330: where the segment start -> end crosses a plane (normal, offset): 1 and the point in *hit; a parallel segment writes FLT_MAX to *hit; 0 when the crossing is outside the segment. */
#include "water.h"

int water_plane_segment_hit(RwV3d *start, RwV3d *end, RwV3d *normal, RwV3d *hit, float offset)
{
    float denom = normal->x * (start->x - end->x) + normal->y * (start->y - end->y) + normal->z * (start->z - end->z);
    double d = fptodp(denom);
    float t, dx, dy, dz;

    if (dpcmp(d, 1e-6) < 0)
        d = dpsub(0.0, d);
    if (dpcmp(d, 1e-6) < 0) {
        hit->x = 3.4028235e38f;   /* the float at 0x410930 (verified) */
        hit->z = 3.4028235e38f;
        hit->y = 3.4028235e38f;
        return 0;
    }
    dx = end->x - start->x;
    dy = end->y - start->y;
    dz = end->z - start->z;
    t = (normal->x * start->x + normal->y * start->y + normal->z * start->z + offset) / denom;
    dx = t * dx;
    dy = t * dy;
    dz = t * dz;
    hit->x = start->x + dx;
    hit->y = start->y + dy;
    hit->z = start->z + dz;
    if (0.0f <= t && t <= 1.0f)
        return 1;
    return 0;
}
