/* collision_circle_vs_wall 0x1a3498: whether the circle overlaps the wall's x/z segment; on overlap writes the push (along the circle centre minus the nearest point, to clear by the radius) to *push and returns 1. Without `end_caps` a nearest point at either end of the segment does not count (verified). */
#include "collision.h"
#include "maths.h"
#include "system.h"

int collision_circle_vs_wall(WallSegment *wall, XzCircle *c, XzPoint *push, int end_caps)
{
    XzPoint near;
    float t, ex, ez, d2, r, dist, k;

    t = collision_segment_closest((XzPoint *)&wall->ax, (XzPoint *)&wall->bx, (XzPoint *)c, &near);
    if (!end_caps) {
        if (t <= 0.0f)
            return 0;
        if (1.0f <= t)
            return 0;
    }
    ex = c->x - near.x;
    ez = c->z - near.z;
    r = c->r;
    d2 = ex * ex + ez * ez;
    if (!(d2 < r * r))
        return 0;
    if (!((double)d2 > 1e-6))
        return 0;
    dist = vu0_sqrt(d2);
    k = (r - dist) / dist;
    push->x = k * ex;
    push->z = k * ez;
    return 1;
}
