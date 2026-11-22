/* collision_circle_rect_push 0x1aa8f0: UNCHECKED (match_check.py: NO MATCH, 13 words differ, ours 130 words,
 * original 130; d.z is computed before d.x to keep them in $f3 and $f8, corner cz*cz/cx*cx swap $f0/$f1, and the
 * first push-along-x block swaps swc1 $f7,4(a3) and sub.s $f0,$f6,$f4).
 * Tests a circle (centre `circle`, radius) against an axis-aligned rectangle (centre `rect`, half extents `half`)
 * in x/z, working from d = circle - rect (the arguments are the original's first and second points; which is which
 * is inferred from the oriented caller); when they overlap writes the push direction (the sign of d on an axis, or
 * the corner's unit direction) to *push and the penetration depth to *depth and returns 1, else 0 (verified). */
#include "collision.h"
#include "maths.h"

int collision_circle_rect_push(XzPoint *rect, XzPoint *circle, XzPoint *half, float radius, XzPoint *push,
                               float *depth)
{
    XzPoint d, a, c;
    float ax, az;
    float hx, hz, rx, rz, dep, sx, sz;
    float zero = 0.0f;

    /* nudge: computing d.z before d.x gives d.z $f3 and d.x $f8; wrapping ax = d.x in do { ... } while (0) keeps
     * the original's mov.s $f4, $f8 before the sign test */
    d.z = circle->z - rect->z;
    d.x = circle->x - rect->x;
    do {
        ax = d.x;
    } while (0);
    if (!(zero <= ax))
        ax = -ax;
    az = d.z;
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
            float d2, dist, px, cx2, cz2, csx, csz;

            c.x = cx;
            c.z = cz;
            cz2 = cz * cz;
            cx2 = cx * cx;
            d2 = cz2 + cx2;
            if (d2 < radius * radius) {
                dist = vu0_sqrt(d2);
                csx = -1.0f;
                if (zero <= d.x)
                    csx = 1.0f;
                px = (csx * cx) / dist;
                csz = -1.0f;
                if (zero <= d.z)
                    csz = 1.0f;
                push->x = px;
                push->z = (csz * cz) / dist;
                *depth = radius - dist;
                goto out1;
            }
            return 0;
        }
        /* nudge: duplicating push->z = zero across the sign branch stops jump2 merging this block with the
         * second push-along-x block below */
        sx = -1.0f;
        if (zero <= d.x) {
            sx = 1.0f;
            push->z = zero;
        } else {
            push->z = zero;
        }
        dep = rx - ax;
        push->x = sx;
        goto fin;
    }
    if (hz < az) {
        sz = -1.0f;
        if (zero <= d.z)
            sz = 1.0f;
        dep = rz - az;
        push->x = zero;
        push->z = sz;
        goto fin;
    }
    if ((hx - ax) <= (hz - az)) {
        dep = rx - ax;
        /* nudge: duplicating the push stores in both arms keeps this block distinct from the one above */
        sx = -1.0f;
        if (zero <= d.x) {
            sx = 1.0f;
            push->x = sx;
            push->z = zero;
        } else {
            push->x = sx;
            push->z = zero;
        }
        goto fin;
    }
    /* nudge: a block-local sign puts the z-push sign in $f1 (like the original) instead of reusing $f3 */
    {
        float t = -1.0f;
        if (zero <= d.z)
            t = 1.0f;
        push->x = zero;
        push->z = t;
        dep = rz - az;
    }
fin:
    *depth = dep;
out1:
    return 1;
}
