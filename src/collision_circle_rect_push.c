/* collision_circle_rect_push 0x1aa8f0: UNCHECKED (match_check.py: NO MATCH, 58 words differ, ours 130 words,
 * original 130; unused start values on dz, ax and dep plus the corner square's source order move the difference
 * vector, zero and the rotated values into the original's registers; left: the two push-along-x blocks, where zero
 * and the sign constants take other registers and the start values cost one mov.s; 2026-11-20: was a forced match,
 * its four register pins and empty asm dropped by the owner's rule of 2026-11-19).
 * Tests a circle (centre `circle`, radius) against an axis-aligned rectangle (centre `rect`, half extents `half`)
 * in x/z, working from d = circle - rect (the arguments are the original's first and second points; which is which
 * is inferred from the oriented caller); when they overlap writes the push direction (the sign of d on an axis, or
 * the corner's unit direction) to *push and the penetration depth to *depth and returns 1, else 0 (verified). */
#include "collision.h"
#include "maths.h"

int collision_circle_rect_push(XzPoint *rect, XzPoint *circle, XzPoint *half, float radius, XzPoint *push, float *depth)
{
    XzPoint d, a, c;
    /* The unused start values on dz, ax and dep are overwritten before their first read; they only
     * change which float registers cc1 gives the live values below. */
    float dx, dz = 0.0f, az;
    float ax = 1.0f;
    float hx, hz, dep = 0.0f, sx, sz;
    float rx, rz;
    float zero = 0.0f;
    float czz;

    dx = circle->x - rect->x;
    d.x = dx;
    dz = circle->z - rect->z;
    d.z = dz;
    ax = dx;

    if (!(zero <= ax))
        ax = -ax;
    az = dz;
    if (!(zero <= az))
        az = -az;
    a.x = ax;
    a.z = az;
    hx = half->x;
    rx = radius + hx;
    if (rx <= ax)
        return 0;
    hz = half->z;
    rz = radius + hz;
    if (rz <= az)
        return 0;
    if (hx < ax) {
        if (hz < az) {
            float cz = az - hz;
            float cx = ax - hx;
            float d2, dist, px, cx2, csx, csz;

            c.x = cx;
            c.z = cz;
            czz = cz * cz;
            cx2 = cx * cx;
            d2 = czz + cx2;

            if (d2 < radius * radius) {
            dist = vu0_sqrt(d2);
            csx = -1.0f;
            if (zero <= dx)
                csx = 1.0f;
            px = (csx * cx) / dist;
            csz = -1.0f;
            if (zero <= dz)
                csz = 1.0f;
            push->x = px;
            push->z = (csz * cz) / dist;
            *depth = radius - dist;
            goto out1;

            }
            return 0;
        }
        {
    dep = rx - ax;
    sx = -1.0f;
    if (zero <= dx)
        sx = 1.0f;
    push->z = zero;
    push->x = sx;
    goto fin;
        }
    }
    if (hz < az || !((hx - ax) <= (hz - az)))
        goto zpush;
    {
    dep = rx - ax;
    sx = -1.0f;
    if (zero <= dx)
        sx = 1.0f;
    push->x = sx;
    push->z = zero;
    goto fin;
    }
zpush:
    sz = -1.0f;
    if (zero <= dz)
        sz = 1.0f;
    push->x = zero;
    push->z = sz;
    dep = rz - az;
fin:
    *depth = dep;
out1:
    return 1;
out0:
    return 0;
}
