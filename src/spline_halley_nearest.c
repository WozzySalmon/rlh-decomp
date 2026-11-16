/* spline_halley_nearest 0x1d7e40: up to ten Halley steps along the walker's spline toward where its distance to
 * the target equals the radius; stops when a step is shorter than `tolerance`. (verified) */
#include "spline.h"

void spline_halley_nearest(SplineWalker *w, float tolerance)
{
    int i = 0;

    do {
        RwV3d p, diff, tangent, accel;
        float c, dot, hd, g2, step;

        if (w->spline->count == 2) {
            float t = w->t;
            float u = 1.0f - t;
            RwV3d *p1 = &w->control[1].pos, *p2 = &w->control[2].pos;

            p.x = u * p1->x + t * p2->x;
            p.y = u * p1->y + t * p2->y;
            p.z = u * p1->z + t * p2->z;
        } else {
            spline_point(&p, &w->control[0].pos, &w->control[1].pos, &w->control[2].pos, &w->control[3].pos, w->t);
        }
        diff.x = p.x - w->target.x;
        diff.y = p.y - w->target.y;
        diff.z = p.z - w->target.z;
        if (w->spline->count == 2) {
            tangent.x = w->control[2].pos.x - w->control[1].pos.x;
            tangent.y = w->control[2].pos.y - w->control[1].pos.y;
            tangent.z = w->control[2].pos.z - w->control[1].pos.z;
        } else {
            spline_tangent(&tangent, &w->control[0].pos, &w->control[1].pos, &w->control[2].pos, &w->control[3].pos, w->t);
        }
        if (w->spline->count == 2) {
            accel.x = 0.0f;
            accel.y = 0.0f;
            accel.z = 0.0f;
        } else {
            catmull_rom_second_derivative(&accel, &w->control[0].pos, &w->control[1].pos, &w->control[2].pos, &w->control[3].pos, w->t);
        }
        g2 = (tangent.x * tangent.x + tangent.y * tangent.y) + tangent.z * tangent.z;
        dot = (tangent.x * diff.x + tangent.y * diff.y) + tangent.z * diff.z;
        hd = (accel.x * diff.x + accel.y * diff.y) + accel.z * diff.z;
        c = ((diff.x * diff.x + diff.y * diff.y) + diff.z * diff.z) - w->radius2;
        step = (-c * dot) / ((dot + dot) * dot + c * (hd + g2));
        spline_advance(w, step);
        i++;
        if (fpu_abs(step) < tolerance)
            break;
    } while (i < 10);
}
