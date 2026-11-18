/* collision_circle_rect_push 0x1aa8f0: byte for byte the original's (match_check.py: MATCH, 2026-11-16, since an
 * empty asm statement is the one RTL difference that stops cc1 merging the original's two identical push-along-x
 * blocks, and a register pin keeps the abs() copy the original makes at 0x1aa914).
 * Tests a circle (centre `circle`, radius) against an axis-aligned rectangle (centre `rect`, half extents `half`)
 * in x/z, working from d = circle - rect (the arguments are the original's first and second points; which is which
 * is inferred from the oriented caller); when they overlap writes the push direction (the sign of d on an axis, or
 * the corner's unit direction) to *push and the penetration depth to *depth and returns 1, else 0 (verified). */
#include "collision.h"
#include "maths.h"

int collision_circle_rect_push(XzPoint *rect, XzPoint *circle, XzPoint *half, float radius, XzPoint *push, float *depth)
{
    XzPoint d, a, c;
    float dx, dz, az;
    register float ax asm("$f4");  /* nudge: the empty asm below stops cc1 copying dx into ax (mov.s $f4,$f8, the original's first word); the pin brings the copy back */
    float hx, hz, dep, sx, sz;
    register float rx asm("$f6"), rz;
    register float zero asm("$f7") = 0.0f;
    register float czz asm("$f0");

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
            cx2 = cx * cx;
            czz = cz * cz;
            d2 = cx2 + czz;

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
    asm volatile("" ::: "memory");  /* nudge: emits no instruction. The original keeps two copies of this "push along x" block (0x1aa8f0+0x158 and +0x1a8) whose words are identical, so cc1's post-reload cross-jump merges them; this insn is the one difference in the RTL and blocks that. */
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
