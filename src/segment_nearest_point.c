/* segment_nearest_point 0x1d8378: the nearest point to the walker's target
 * on the straight segment from control[1] to control[2]. *share gets its
 * share along the segment (0 before the start, 1 past the end); the
 * squared distance to the target is returned (verified). */
#include "spline.h"

float segment_nearest_point(SplineWalker *w, float *share)
{
    RwV3d *a = &w->control[1].pos;
    RwV3d *b = &w->control[2].pos;
    RwV3d *p = &w->target;
    float pax = p->x - a->x, pay = p->y - a->y, paz = p->z - a->z;
    float pbx = p->x - b->x, pby = p->y - b->y, pbz = p->z - b->z;
    float dx = b->x - a->x, dy = b->y - a->y, dz = b->z - a->z;
    float along = pax * dx + pay * dy + paz * dz;

    if (0.0f <= along) {
        if (pbx * dx + pby * dy + pbz * dz <= 0.0f) {
            float t = along / (dx * dx + dy * dy + dz * dz);
            float rx = pax - t * dx, ry = pay - t * dy, rz = paz - t * dz;

            *share = t;
            return rx * rx + ry * ry + rz * rz;
        }
        *share = 1.0f;
        return pbx * pbx + pby * pby + pbz * pbz;
    }
    *share = 0.0f;
    return pax * pax + pay * pay + paz * paz;
}
