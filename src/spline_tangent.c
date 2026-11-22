/* spline_tangent 0x1d8a48: byte for byte the original's (match_check.py: MATCH, 2026-11-21, direct stack RwV3d
 * scaling and summing without manual load temporaries).
 * The Catmull-Rom curve's first derivative at t, from four control points. (verified)
 *
 * Values (inferred from the original's words):
 *   out->x = ((b0*p0->x + b1*p1->x) + b2*p2->x) + b3*p3->x, and likewise for y and z.
 * Each control point is scaled into a stack RwV3d and summed in order into stack RwV3d
 * temporaries (matching spline_point.c's pattern; verified from the words).
 */
#include "spline.h"

RwV3d *spline_tangent(RwV3d *out, RwV3d *p0, RwV3d *p1, RwV3d *p2, RwV3d *p3, float t)
{
    float t2 = t * t;
    float b0 = t2 * -1.5f + (t + t) - 0.5f;
    float b1 = t2 * 4.5f - t * 5.0f;
    float b2 = t2 * -4.5f + t * 4.0f + 0.5f;
    float b3 = t2 * 1.5f - t;
    RwV3d s012, s01;
    RwV3d v0, v1, v2, v3;

    v0.x = b0 * p0->x;
    v0.y = b0 * p0->y;
    v0.z = b0 * p0->z;
    v1.x = b1 * p1->x;
    v1.y = b1 * p1->y;
    v1.z = b1 * p1->z;
    s01.x = v0.x + v1.x;
    s01.y = v0.y + v1.y;
    s01.z = v0.z + v1.z;
    v2.x = b2 * p2->x;
    v2.y = b2 * p2->y;
    v2.z = b2 * p2->z;
    s012.x = s01.x + v2.x;
    s012.y = s01.y + v2.y;
    s012.z = s01.z + v2.z;
    v3.x = b3 * p3->x;
    v3.y = b3 * p3->y;
    v3.z = b3 * p3->z;
    out->x = s012.x + v3.x;
    out->y = s012.y + v3.y;
    out->z = s012.z + v3.z;
    return out;
}
