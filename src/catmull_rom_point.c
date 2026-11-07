/* catmull_rom_point 0x1d8cf0: the same Catmull-Rom point as spline_point, with the basis kept in locals (verified: same weights). */
#include "path.h"

void catmull_rom_point(RwV3d *out, SplinePoint *p0, SplinePoint *p1, SplinePoint *p2, SplinePoint *p3, float t)
{
    float t2 = t * t;
    float t3 = t2 * t;
    float b0 = (t3 * -0.5f + t2) - t * 0.5f;
    float b1 = (t3 * 1.5f - t2 * 2.5f) + 1.0f;
    float b2 = (t3 * -1.5f + (t2 + t2)) + t * 0.5f;
    float b3 = t3 * 0.5f - t2 * 0.5f;

    out->x = ((p0->pos.x * b0 + p1->pos.x * b1) + p2->pos.x * b2) + p3->pos.x * b3;
    out->y = ((p0->pos.y * b0 + p1->pos.y * b1) + p2->pos.y * b2) + p3->pos.y * b3;
    out->z = ((p0->pos.z * b0 + p1->pos.z * b1) + p2->pos.z * b2) + p3->pos.z * b3;
}
