/* spline_newton_crossing 0x1d7bd0: UNCHECKED (match_check.py: NO MATCH, 24 words differ, ours 156 words, original
 * 156; plain C keeps the stack order but puts the blend's products and late loads in other float registers).
 * The blend's products and stores are in the original's stack order; no compiler trick remains.
 * Up to ten Newton steps along the walker's spline toward where its distance to the target equals the radius;
 * stops when a step is shorter than `tolerance`. */
#include "spline.h"
#include "system.h"

void spline_newton_crossing(SplineWalker *w, float tolerance)
{
    int i = 0;

    do {
        RwV3d diff, p;
        float dot, step;
        double length;

        if (w->spline->count == 2) {
            float y2;
            float u;
            float z1;
            float y1;
            float x1;
            float x2;
            float t;
            float z2;
            float az;
            float ax;
            float ay;
            float bx;
            float px;
            float by;
            float bz;
            float py;
            float pz;
            RwV3d *p1 = &w->control[1].pos, *p2 = &w->control[2].pos;
            RwV3d a, b;

            t = w->t;
            u = 1.0f - t;
            z1 = p1->z;
            x1 = p1->x;
            y1 = p1->y;
            ax = x1 * u;
            x2 = p2->x;
            az = z1 * u;
            a.z = az;
            ay = u * y1;
            bx = t * x2;
            a.y = ay;
            a.x = ax;
            px = ax + bx;
            y2 = p2->y;
            z2 = p2->z;
            p.x = px;
            bz = t * z2;
            by = t * y2;
            b.x = bx;
            py = ay + by;
            p.y = py;
            b.y = by;
            pz = bz + az;
            p.z = pz;
            b.z = bz;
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
            RwV3d *p1 = &w->control[1].pos, *p2 = &w->control[2].pos;

            p.y = p2->y - p1->y;
            p.z = p2->z - p1->z;
            p.x = p2->x - p1->x;
        } else {
            spline_tangent(&p, &w->control[0].pos, &w->control[1].pos, &w->control[2].pos, &w->control[3].pos, w->t);
        }
        { float py, pz, px2;
          float dy2, dz2;
          float dx = diff.x, dy = diff.y, dz = diff.z;
          px2 = p.x; py = p.y; pz = p.z;
          dy2 = dy * dy; dz2 = dz * dz;
          { float acc;
            acc = (dx * dx + dy2) + dz2;
            dot = (dx * px2 + dy * py) + dz * pz;
            acc = acc - w->radius2;
            acc = -acc;
            step = acc / (dot + dot); } }
        spline_advance(w, step);
        length = step;
        if (length < 0.0)
            length = 0.0 - length;
        if (length < (double)tolerance)
            break;
        i++;
    } while (i < 10);
}
