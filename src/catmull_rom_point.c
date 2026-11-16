/* catmull_rom_point 0x1d8cf0: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the four
 * basis weights are one float b[4] array on the stack (its stores stay, as the original's 16-byte frame shows)).
 * The same Catmull-Rom point as spline_point, with the basis kept in locals (verified: same weights). */
#include "path.h"

void catmull_rom_point(RwV3d *out, SplinePoint *p0, SplinePoint *p1, SplinePoint *p2, SplinePoint *p3, float t)
{
    float t2 = t * t;
    float t3 = t2 * t;
    float b[4];

    b[0] = (t3 * -0.5f + t2) - t * 0.5f;
    b[1] = (t3 * 1.5f - t2 * 2.5f) + 1.0f;
    b[2] = (t3 * -1.5f + (t2 + t2)) + t * 0.5f;
    b[3] = t3 * 0.5f - t2 * 0.5f;

    out->x = ((p0->pos.x * b[0] + p1->pos.x * b[1]) + p2->pos.x * b[2]) + p3->pos.x * b[3];
    out->y = ((p0->pos.y * b[0] + p1->pos.y * b[1]) + p2->pos.y * b[2]) + p3->pos.y * b[3];
    out->z = ((p0->pos.z * b[0] + p1->pos.z * b[1]) + p2->pos.z * b[2]) + p3->pos.z * b[3];
}
