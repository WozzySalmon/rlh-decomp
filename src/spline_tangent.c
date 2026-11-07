/* spline_tangent 0x1d8a48: the Catmull-Rom curve's first derivative at t, from four control points. (verified) */
#include "spline.h"

void spline_tangent(RwV3d *out, RwV3d *p0, RwV3d *p1, RwV3d *p2, RwV3d *p3, float t)
{
    float t2 = t * t;
    float b0 = (t2 * -1.5f + (t + t)) - 0.5f;
    float b1 = t2 * 4.5f - t * 5.0f;
    float b2 = (t2 * -4.5f + t * 4.0f) + 0.5f;
    float b3 = t2 * 1.5f - t;

    out->x = ((b0 * p0->x + b1 * p1->x) + b2 * p2->x) + b3 * p3->x;
    out->y = ((b0 * p0->y + b1 * p1->y) + b2 * p2->y) + b3 * p3->y;
    out->z = ((b0 * p0->z + b1 * p1->z) + b2 * p2->z) + b3 * p3->z;
}
