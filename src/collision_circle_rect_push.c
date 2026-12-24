/* collision_circle_rect_push 0x1aa8f0: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since it is
 * written plainly, with small inline helpers for the size and the sign of a number and for setting a point).
 * Tests a circle (centre `circle`, radius) against an axis-aligned rectangle (centre `rect`, half extents `half`) in
 * x/z, working from d = circle - rect (the arguments are the original's first and second points; which is which is
 * inferred from the oriented caller); when they overlap writes the push direction (the sign of d on an axis, or the
 * corner's unit direction) to *push and the penetration depth to *depth and returns 1, else 0 (verified). */
#include "collision.h"
#include "maths.h"

static inline float sign_f(float x)
{
    return x >= 0.0f ? 1.0f : -1.0f;
}
#define SIGN_F(x) ((x) >= 0.0f ? 1.0f : -1.0f)
static inline float abs_f(float x)
{
    return x >= 0.0f ? x : -x;
}
#define ABS_F(x) ((x) >= 0.0f ? (x) : -(x))

static inline float fabs_i(float x)
{
    if (x < 0.0f)
        x = -x;
    return x;
}

static inline void set_xz(XzPoint *p, float x, float z)
{
    p->x = x;
    p->z = z;
}

static inline void vec_abs(XzPoint *to, XzPoint *from)
{
    to->x = from->x >= 0.0f ? from->x : -from->x;
    to->z = from->z >= 0.0f ? from->z : -from->z;
}

static inline void set_zx(XzPoint *p, float x, float z)
{
    p->z = z;
    p->x = x;
}

int collision_circle_rect_push(XzPoint *rect, XzPoint *circle, XzPoint *half, float radius, XzPoint *push,
                               float *depth)
{
    XzPoint d;
    XzPoint a;
    float rx, rz;

    d.x = circle->x - rect->x;
    d.z = circle->z - rect->z;
    {
        float x = abs_f(d.x);
        float z = abs_f(d.z);

        a.x = x;
        a.z = z;
    }
    rx = radius + half->x;
    if (rx <= a.x)
        return 0;
    rz = radius + half->z;
    if (rz <= a.z)
        return 0;
    if (a.x > half->x) {
        if (a.z > half->z) {
            XzPoint c;
            float distance;

            c.x = a.x - half->x;
            c.z = a.z - half->z;
            distance = c.x * c.x + c.z * c.z;
            if (distance < radius * radius) {
                float x, z;

                distance = vu0_sqrt(distance);
                x = (sign_f(d.x)) * c.x / distance;
                z = (sign_f(d.z)) * c.z / distance;
                push->x = x;
                push->z = z;
                *depth = radius - distance;
            } else {
                return 0;
            }
        } else {
            push->x = sign_f(d.x);
            push->z = 0.0f;
            *depth = rx - a.x;
        }
    } else if (a.z > half->z) {
        set_xz(push, 0.0f, sign_f(d.z));
        *depth = rz - a.z;
    } else if (half->x - a.x <= half->z - a.z) {
        push->x = sign_f(d.x);
        push->z = 0.0f;
        *depth = rx - a.x;
    } else {
        set_xz(push, 0.0f, sign_f(d.z));
        *depth = rz - a.z;
    }
    return 1;
}
