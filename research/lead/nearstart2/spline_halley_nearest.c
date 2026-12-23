/* spline_halley_nearest 0x1d7e40 */
#include "spline.h"

void spline_halley_nearest(SplineWalker *w, float tolerance)
{
    int i = 0;

    for (i = 0; i < 10; i++) {
        RwV3d diff, p;
        RwV3d a, b;
        float c, dot, hd, g2, step;

        if (w->spline->count == 2) {
            float u = 1.0f - w->t;
            RwV3d *p1 = &w->control[1].pos, *p2 = &w->control[2].pos;

            float qz = p1->z;
            float rx = p2->x, ry = p2->y, rz = p2->z;

            a.x = u * p1->x;
            a.y = u * p1->y;
            a.z = u * qz;
            b.x = w->t * rx;
            b.y = w->t * ry;
            b.z = w->t * rz;
            p.x = a.x + b.x;
            p.y = a.y + b.y;
            p.z = a.z + b.z;
        } else {
            spline_point(&p, &w->control[0].pos, &w->control[1].pos, &w->control[2].pos, &w->control[3].pos, w->t);
        }
        {
            RwV3d *tp = &w->target;
            float ty = tp->y, tz = tp->z;

            diff.x = p.x - tp->x;
            diff.y = p.y - ty;
            diff.z = p.z - tz;
        }
        if (w->spline->count == 2) {
            RwV3d *q1 = &w->control[1].pos, *q2 = &w->control[2].pos;
            p.y = q2->y - q1->y;
            p.z = q2->z - q1->z;
            p.x = q2->x - q1->x;
        } else {
            spline_tangent(&p, &w->control[0].pos, &w->control[1].pos, &w->control[2].pos, &w->control[3].pos, w->t);
        }
        if (w->spline->count == 2) {
            a.x = 0.0f;
            a.y = 0.0f;
            a.z = 0.0f;
        } else {
            catmull_rom_second_derivative(&a, &w->control[0].pos, &w->control[1].pos, &w->control[2].pos, &w->control[3].pos, w->t);
        }
        c = ((diff.x * diff.x + diff.y * diff.y) + diff.z * diff.z) - w->radius2;
        dot = (p.x * diff.x + p.y * diff.y) + p.z * diff.z;
        hd = (a.x * diff.x + a.y * diff.y) + a.z * diff.z;
        g2 = (p.x * p.x + p.y * p.y) + p.z * p.z;
        step = (-c * dot) / ((dot + dot) * dot + c * (hd + g2));
        spline_advance(w, step);
        if (fpu_abs(step) < tolerance)
            break;
    }
}
