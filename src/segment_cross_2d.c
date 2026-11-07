/* segment_cross_2d 0x1b99d0: intersects segment a0-a1 with a2-a3 in the X-Y plane; on a crossing writes the point to out and returns 1, else 0. */
#include "maths.h"

int segment_cross_2d(RwV3d *a0, RwV3d *a1, RwV3d *b0, RwV3d *b1, float *out)
{
    float bx = b1->x - b0->x;
    float by = b1->y - b0->y;
    float ay = a1->y - a0->y;
    float ax = a1->x - a0->x;
    float det = by * ax - bx * ay;
    float dx;
    float dy;
    float t;
    float u;

    if (det == 0.0f)
        return 0;
    dy = a0->y - b0->y;
    dx = a0->x - b0->x;
    t = (bx * dy - by * dx) / det;
    u = (ax * dy - ay * dx) / det;
    if (t < 0.0f)
        return 0;
    if (1.0f < t)
        return 0;
    if (u < 0.0f)
        return 0;
    if (1.0f < u)
        return 0;
    out[0] = a0->x + t * ax;
    out[1] = a0->y + t * (a1->y - a0->y);
    return 1;
}
