/* collision_segment_in_circle 0x1aa2e8: whether the x/z segment a-b touches the circle (centre c, radius r): either end inside, or the circle's centre within r of the segment's infinite line (the closest point is not clamped to the ends; a segment shorter than 1e-5 squared gives 0 unless an end was inside; verified). */
#include "collision.h"

int collision_segment_in_circle(XzPoint *a, XzPoint *b, XzPoint *c, float radius)
{
    float r2 = radius * radius;
    float dx = a->x - c->x, dz = a->z - c->z;
    float ex, ez, sx, sz, len2, t, px, pz;

    if (dx * dx + dz * dz <= r2)
        return 1;
    ex = b->x - c->x;
    ez = b->z - c->z;
    if (ex * ex + ez * ez <= r2)
        return 1;
    sx = ex - dx;
    sz = ez - dz;
    len2 = sx * sx + sz * sz;
    if (len2 < 1e-5f)
        return 0;
    t = (dx * sx + dz * sz) / len2;
    px = dx - t * sx;
    pz = dz - t * sz;
    if (px * px + pz * pz <= r2)
        return 1;
    return 0;
}
