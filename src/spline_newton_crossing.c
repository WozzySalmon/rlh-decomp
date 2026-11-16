/* spline_newton_crossing 0x1d7bd0: up to ten Newton steps along the walker's spline toward where its distance to
 * the target equals the radius; stops when a step is shorter than `tolerance`. */
#include "spline.h"
#include "system.h"

void spline_newton_crossing(SplineWalker *w, float tolerance)
{
    int i = 0;

    do {
        RwV3d p, diff, tangent;
        float t = w->t;
        float dot, step;
        double length;

        if (w->spline->count == 2) {
            float u = 1.0f - t;
            RwV3d *p1 = &w->control[1].pos, *p2 = &w->control[2].pos;

            p.x = u * p1->x + t * p2->x;
            p.y = u * p1->y + t * p2->y;
            p.z = u * p1->z + t * p2->z;
        } else {
            spline_point(&p, &w->control[0].pos, &w->control[1].pos, &w->control[2].pos, &w->control[3].pos, t);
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
        step = diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
        dot = diff.x * tangent.x + diff.y * tangent.y + diff.z * tangent.z;
        step = -(step - w->radius2) / (dot + dot);
        spline_advance(w, step);
        length = step;
        if (length < 0.0)
            length = 0.0 - length;
        if (length < (double)tolerance)
            break;
        i++;
    } while (i < 10);
}
