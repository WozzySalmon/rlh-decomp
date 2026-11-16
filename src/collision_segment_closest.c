/* collision_segment_closest 0x1a32f8: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the
 * dot product reads the segment's vector from b and a again (not dx, dz), and the original's three XzPoint stack
 * structs (result, t times the direction, the direction's copy) are locals).
 * The point of the x/z segment a-b nearest p, clamped to the ends, into *out; returns the fraction along a-b
 * before clamping (0 for a degenerate segment, whose point is a; verified). */
#include "collision.h"
#include "system.h"

float collision_segment_closest(XzPoint *a, XzPoint *b, XzPoint *p, XzPoint *out)
{
    float dx, dz;
    float len2, t;
    XzPoint r, q, e;   /* the original's stack structs: the result, t times the direction, the direction's copy */

    dx = b->x - a->x;
    dz = b->z - a->z;
    len2 = dx * dx + dz * dz;
    if ((double)len2 < 1e-6) {
        *out = *a;
        return 0.0f;
    }
    /* the original reads the segment's vector again here, not dx and dz (its loads make GCC keep copies of b's fields) */
    t = ((p->x - a->x) * (b->x - a->x) + (p->z - a->z) * (b->z - a->z)) / len2;
    if (t <= 0.0f) {
        r.x = a->x;
        r.z = a->z;
    } else if (1.0f <= t) {
        r.x = b->x;
        r.z = b->z;
    } else {
        e.x = dx;
        e.z = dz;
        q.x = t * e.x;
        q.z = t * e.z;
        r.x = a->x + q.x;
        r.z = a->z + q.z;
    }
    *out = r;
    return t;
}
