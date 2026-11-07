/* spline_point 0x1d88e8: the Catmull-Rom point at t (0..1) between p1 and p2, from four control points. (verified) */
#include "spline.h"

void spline_point(RwV3d *out, RwV3d *p0, RwV3d *p1, RwV3d *p2, RwV3d *p3, float t)
{
    float t2 = t * t;
    float t3 = t2 * t;
    float b0 = (t3 * -0.5f + t2) - t * 0.5f;
    float b1 = (t3 * 1.5f - t2 * 2.5f) + 1.0f;
    float b2 = (t3 * -1.5f + (t2 + t2)) + t * 0.5f;
    float b3 = t3 * 0.5f - t2 * 0.5f;

    out->x = ((b0 * p0->x + b1 * p1->x) + b2 * p2->x) + b3 * p3->x;
    out->y = ((b0 * p0->y + b1 * p1->y) + b2 * p2->y) + b3 * p3->y;
    out->z = ((b0 * p0->z + b1 * p1->z) + b2 * p2->z) + b3 * p3->z;
}
