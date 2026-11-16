/* collision_circle_vs_wall 0x1a3498: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the
 * difference and the push each a stack struct of their own (so the difference keeps its two fields in memory
 * across the double compare), and the overlap test one `if` whose failure returns 0 at the end).
 * Whether the circle overlaps the wall's x/z segment; on overlap writes the push (along the circle centre minus
 * the nearest point, to clear by the radius) to *push and returns 1. Without `end_caps` a nearest point at either
 * end of the segment does not count (verified). */
#include "collision.h"
#include "maths.h"
#include "system.h"

int collision_circle_vs_wall(WallSegment *wall, XzCircle *c, XzPoint *push, int end_caps)
{
    XzPoint near;
    XzPoint d;
    XzPoint p;
    float t, d2, r, dist, k;

    t = collision_segment_closest((XzPoint *)&wall->ax, (XzPoint *)&wall->bx, (XzPoint *)c, &near);
    if (!end_caps) {
        if (t <= 0.0f)
            return 0;
        if (1.0f <= t)
            return 0;
    }
    d.x = c->x - near.x;
    d.z = c->z - near.z;
    r = c->r;
    d2 = d.x * d.x + d.z * d.z;
    if (d2 < r * r && (double)d2 > 1e-6) {
        dist = vu0_sqrt(d2);
        k = (r - dist) / dist;
        p.x = k * d.x;
        p.z = k * d.z;
        *push = p;
        return 1;
    }
    return 0;
}
