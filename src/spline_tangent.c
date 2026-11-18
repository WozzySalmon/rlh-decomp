/* spline_tangent 0x1d8a48: byte for byte the original's (match_check.py: MATCH, 2026-11-18, since the dead s3.x
 * store moved to the tail with p3->x held in $f9).
 * The Catmull-Rom curve's first derivative at t, from four control points. (verified)
 *
 * Values (inferred from the original's words, and the same as src/spline_tangent.c):
 *   out->x = ((b0*p0->x + b1*p1->x) + b2*p2->x) + b3*p3->x, and likewise for y and z.
 * The dead s0..s3, sum2 and sum3 stores are kept because the original writes them. The tail stores are issued
 * in the original's order. Seven float register pins keep the original's arithmetic and stack-slot allocation.
 * Needs include/spline.h:48 to declare RwV3d *spline_tangent(...): the original returns out. (verified)
 */
#include "spline.h"

RwV3d *spline_tangent(RwV3d *out, RwV3d *p0, RwV3d *p1, RwV3d *p2, RwV3d *p3, float t)
{
    register float q11 asm("$f9"); /* nudge: p3->x stays in $f9 when the dead store moves to the tail */
    float t2, b0, b1, b2, b3, q0, q1, q2, q3, q4, q5, q6, q7, q8, q9;
    RwV3d sum3, sum2, s0, s1, s2, s3;
    float outx;
    register float q10 asm("$f13"); /* nudge: p3->z stays in $f13, the original's mul.s $f13,$f3,$f13 */
    register float sx asm("$f4");   /* nudge: the original's sum2.x hold in $f4 */
    register float tz asm("$f8");   /* nudge: the original's sum3.z hold in $f8 */
    register float ty asm("$f7");   /* nudge: the original's sum3.y hold in $f7 */
    register float sy asm("$f12");  /* nudge: the original's sum2.y hold in $f12 */
    register float sz asm("$f14");  /* nudge: the original's sum2.z hold in $f14 */

    t2 = t * t;
    b0 = t2 * -1.5f + (t + t) - 0.5f;
    b1 = t2 * 4.5f - t * 5.0f;
    b2 = t2 * -4.5f + t * 4.0f + 0.5f;
    b3 = t2 * 1.5f - t;
    q0 = p0->x;
    q1 = p0->z;
    q2 = p0->y;
    q3 = p1->z;
    q4 = p1->x;
    q5 = p1->y;
    q6 = p2->y;
    q7 = p2->x;
    q8 = p2->z;
    q9 = p3->y;
    q10 = p3->z;
    q11 = p3->x;
    s0.x = b0 * q0;
    s0.y = b0 * q2;
    s0.z = b0 * q1;
    s1.x = b1 * q4;
    s1.y = b1 * q5;
    s1.z = b1 * q3;
    sx = s0.x + s1.x;
    sy = s0.y + s1.y;
    s2.x = b2 * q7;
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
    s3.x = b3 * q11;
    s3.y = b3 * q9;
    s3.z = b3 * q10;
    sum2.y = sy;
    outx = sum3.x + s3.x;
    sx = tz + s3.z;   /* sx is free again: the original adds out->z in the same $f4 */
    out->x = outx;
    out->z = sx;
    out->y = ty + s3.y;
    return out;
}
