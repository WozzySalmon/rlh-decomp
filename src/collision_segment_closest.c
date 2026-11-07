/* collision_segment_closest 0x1a32f8: the point of the x/z segment a-b nearest p, clamped to the ends, into *out; returns the fraction along a-b before clamping (0 for a degenerate segment, whose point is a; verified). */
#include "collision.h"
#include "system.h"

float collision_segment_closest(XzPoint *a, XzPoint *b, XzPoint *p, XzPoint *out)
{
    float ax = a->x, az = a->z, bx = b->x, bz = b->z;
    float dx = bx - ax, dz = bz - az;
    float len2 = dx * dx + dz * dz;
    float t;
    XzPoint r;

    if ((double)len2 < 1e-6) {
        *out = *a;
        return 0.0f;
    }
    t = ((p->x - ax) * dx + (p->z - az) * dz) / len2;
    if (t <= 0.0f) {
        r.x = ax;
        r.z = az;
    } else if (1.0f <= t) {
        r.x = bx;
        r.z = bz;
    } else {
        r.x = ax + t * dx;
        r.z = az + t * dz;
    }
    *out = r;
    return t;
}
