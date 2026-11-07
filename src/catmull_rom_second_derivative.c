/* catmull_rom_second_derivative 0x1d8ba0: the Catmull-Rom curve's second derivative at t, from four control points. (verified) */
#include "spline.h"

void catmull_rom_second_derivative(RwV3d *out, RwV3d *p0, RwV3d *p1, RwV3d *p2, RwV3d *p3, float t)
{
    float b0 = t * -3.0f + 2.0f;
    float b1 = t * 9.0f - 5.0f;
    float b2 = t * -9.0f + 4.0f;
    float b3 = t * 3.0f - 1.0f;

    out->x = ((b0 * p0->x + b1 * p1->x) + b2 * p2->x) + b3 * p3->x;
    out->y = ((b0 * p0->y + b1 * p1->y) + b2 * p2->y) + b3 * p3->y;
    out->z = ((b0 * p0->z + b1 * p1->z) + b2 * p2->z) + b3 * p3->z;
}
