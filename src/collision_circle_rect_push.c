/* collision_circle_rect_push 0x1aa8f0: tests a circle (centre `circle`, radius) against an axis-aligned rectangle
 * (centre `rect`, half extents `half`) in x/z, working from d = circle - rect (the arguments are the original's
 * first and second points; which is which is inferred from the oriented caller); when they overlap writes the push
 * direction (the sign of d on an axis, or the corner's unit direction) to *push and the penetration depth to
 * *depth and returns 1, else 0 (verified). */
#include "collision.h"
#include "maths.h"

int collision_circle_rect_push(XzPoint *rect, XzPoint *circle, XzPoint *half, float radius, XzPoint *push, float *depth)
{
    float dx = circle->x - rect->x;
    float dz = circle->z - rect->z;
    float ax = dx, az = dz;
    float hx, hz;

    if (!(0.0f <= ax))
        ax = -ax;
    if (!(0.0f <= az))
        az = -az;
    hx = half->x;
    if (radius + hx <= ax)
        return 0;
    hz = half->z;
    if (radius + hz <= az)
        return 0;
    if (hx < ax) {
        if (hz < az) {
            float cz = az - hz;
            float cx = ax - hx;
            float d2 = cx * cx + cz * cz;
            float dist, sx, sz;

            if (!(d2 < radius * radius))
                return 0;
            dist = vu0_sqrt(d2);
            sx = (0.0f <= dx) ? 1.0f : -1.0f;
            sz = (0.0f <= dz) ? 1.0f : -1.0f;
            push->x = (sx * cx) / dist;
            push->z = (sz * cz) / dist;
            *depth = radius - dist;
            return 1;
        }
        push->x = (0.0f <= dx) ? 1.0f : -1.0f;
        push->z = 0.0f;
        *depth = (radius + hx) - ax;
        return 1;
    }
    if (hz < az || !((hx - ax) <= (hz - az))) {
        push->z = (0.0f <= dz) ? 1.0f : -1.0f;
        push->x = 0.0f;
        *depth = (radius + hz) - az;
        return 1;
    }
    push->x = (0.0f <= dx) ? 1.0f : -1.0f;
    push->z = 0.0f;
    *depth = (radius + hx) - ax;
    return 1;
}
