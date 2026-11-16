/* water_plane_segment_hit 0x1e2330: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the
 * inputs are cached in float locals in a found declaration order, 0.0 is a double local, d is compared with 0.0
 * before 1e-6, and the hit point goes through three stack RwV3d).
 * Where the segment start -> end crosses a plane (normal, offset): 1 and the point in *hit; a parallel segment
 * writes FLT_MAX to *hit; 0 when the crossing is outside the segment. */
#include "water.h"

int water_plane_segment_hit(RwV3d *start, RwV3d *end, RwV3d *normal, RwV3d *hit, float offset)
{
    double zero = 0.0;
    /* the nine inputs are read once into locals, in this declaration order (it decides the float registers); the three RwV3d are the original's stack vectors */
    float nx = normal->x, sx = start->x, ny = normal->y, nz = normal->z, ex = end->x, sy = start->y, ey = end->y, sz = start->z, ez = end->z;
    float denom = nx * (sx - ex) + ny * (sy - ey) + nz * (sz - ez);
    double d = fptodp(denom);
    RwV3d pt, scaled, delta;
    float t;

    if (dpcmp(d, zero) < 0)
        d = dpsub(zero, d);
    if (dpcmp(d, 1e-6) < 0) {
        hit->z = 3.4028235e38f;   /* FLT_MAX: the float at 0x410930 (verified) */
        hit->y = 3.4028235e38f;
        hit->x = 3.4028235e38f;
        return 0;
    }
    delta.x = ex - sx;
    delta.y = ey - sy;
    delta.z = ez - sz;
    t = (nx * sx + ny * sy + nz * sz + offset) / denom;
    scaled.x = t * delta.x;
    scaled.y = t * delta.y;
    scaled.z = t * delta.z;
    pt.x = sx + scaled.x;
    pt.y = sy + scaled.y;
    pt.z = sz + scaled.z;
    hit->x = pt.x;
    hit->y = pt.y;
    hit->z = pt.z;
    if (0.0f <= t && t <= 1.0f)
        return 1;
    return 0;
}
