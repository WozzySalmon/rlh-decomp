/* spline_tangent 0x1d8a48: UNCHECKED (match_check.py: NO MATCH, 45 words differ, ours 86 words, original 86; the
 * curve's products, sums and coefficients take other float registers and the schedule follows them).
 * The Catmull-Rom curve's first derivative at t, from four control points. (verified)
 *
 * Values (inferred from the original's words):
 *   out->x = ((b0*p0->x + b1*p1->x) + b2*p2->x) + b3*p3->x, and likewise for y and z.
 * The dead s0..s3, sum2 and sum3 stores are kept because the original writes them. (verified)
 * The coefficient and control-point loads are issued in the order that brings the compiler
 * closest to the original's float register map; p2->x, p3->z and p3->x are read at their use.
 * Needs include/spline.h:48 to declare RwV3d *spline_tangent(...): the original returns out. (verified)
 */
#include "spline.h"
RwV3d *spline_tangent(RwV3d *out, RwV3d *p0, RwV3d *p1, RwV3d *p2, RwV3d *p3, float t)
{
    float t2;
    float b0;
    float b1;
    float b2;
    float b3;
    float q0;
    float q1;
    float q2;
    float q3;
    float q4;
    float q5;
    float q6;
    float q8;
    float q9;
    RwV3d sum3;
    RwV3d sum2;
    RwV3d s0;
    RwV3d s1;
    RwV3d s2;
    RwV3d s3;
    float outx;
    float sx;
    float sy;
    float sz;
    float ty;
    float tz;

    t2 = t * t;
    b1 = t2 * 4.5f - t * 5.0f;
    b2 = t2 * -4.5f + t * 4.0f + 0.5f;
    b3 = t2 * 1.5f - t;
    b0 = t2 * -1.5f + (t + t) - 0.5f;
    q0 = p0->x;
    q2 = p0->y;
    q1 = p0->z;
    q3 = p1->z;
    q4 = p1->x;
    q5 = p1->y;
    q8 = p2->z;
    q6 = p2->y;
    q9 = p3->y;
    s0.x = b0 * q0;
    s0.y = b0 * q2;
    s0.z = b0 * q1;
    s1.x = b1 * q4;
    s1.y = b1 * q5;
    s1.z = b1 * q3;
    sx = s0.x + s1.x;
    sy = s0.y + s1.y;
    s2.x = b2 * p2->x;
    sz = s0.z + s1.z;
    s2.y = b2 * q6;
    s2.z = b2 * q8;
    sum3.x = sx + s2.x;
    sum2.x = sx;
    tz = sz + s2.z;
    ty = sy + s2.y;
    sum3.y = ty;
    sum2.z = sz;
    sum3.z = tz;
    s3.x = b3 * p3->x;
    s3.y = b3 * q9;
    s3.z = b3 * p3->z;
    sum2.y = sy;
    outx = sum3.x + s3.x;
    sx = tz + s3.z;
    out->x = outx;
    out->z = sx;
    out->y = ty + s3.y;
    return out;
}
