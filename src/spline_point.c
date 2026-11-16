/* spline_point 0x1d88e8: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since it writes each
 * control point's scaled vector to the stack, sums them in the compiler's own statement order, and returns out (a
 * header proposal: spline_point returns RwV3d *)).
 * The Catmull-Rom point at t (0..1) between p1 and p2, from four control points: each control point scaled by its
 * weight into its own vector, then summed in order, as the original does on the stack. Returns out (inferred: v0 =
 * a0 at the return). (verified) */
#include "spline.h"

RwV3d *spline_point(RwV3d *out, RwV3d *p0, RwV3d *p1, RwV3d *p2, RwV3d *p3, float t)
{
    float t2 = t * t;
    float t3 = t2 * t;
    float b0 = (t3 * -0.5f + t2) - t * 0.5f;
    float b1 = (t3 * 1.5f - t2 * 2.5f) + 1.0f;
    float b2 = (t3 * -1.5f + (t2 + t2)) + t * 0.5f;
    float b3 = t3 * 0.5f - t2 * 0.5f;
    RwV3d s012, s01;
    RwV3d v0, v1, v2, v3;

    v3.x = b3 * p3->x;
    v1.x = b1 * p1->x;
    v0.x = b0 * p0->x;
    s01.x = v0.x + v1.x;
    v2.x = b2 * p2->x;
    v0.y = b0 * p0->y;
    v2.y = b2 * p2->y;
    v0.z = b0 * p0->z;
    v1.y = b1 * p1->y;
    v1.z = b1 * p1->z;
    s01.y = v0.y + v1.y;
    v3.y = b3 * p3->y;
    s01.z = v0.z + v1.z;
    s012.x = s01.x + v2.x;
    v2.z = b2 * p2->z;
    s012.z = s01.z + v2.z;
    v3.z = b3 * p3->z;
    out->x = s012.x + v3.x;
    s012.y = s01.y + v2.y;
    out->y = s012.y + v3.y;
    out->z = s012.z + v3.z;
    return out;
}
