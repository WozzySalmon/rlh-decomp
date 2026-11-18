/* spline_newton_crossing 0x1d7bd0: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the
 * two-point blend uses register-pinned point/product locals and empty-asm scheduling barriers to hold the late
 * p2.y/p2.z loads, and the step/dot tail uses one pinned accumulator with left-associated sums).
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
            register float t asm("$f3");
            register float u asm("$f1");
            register float z1 asm("$f6"), x1 asm("$f2"), y1 asm("$f0");
            register float x2 asm("$f5"), y2 asm("$f0"), z2 asm("$f4");
            register float az asm("$f6"), ax asm("$f2"), ay asm("$f1");
            register float bx asm("$f5"), px asm("$f2"), by asm("$f0");
            register float bz asm("$f3"), py asm("$f1"), pz asm("$f6");
            RwV3d *p1 = &w->control[1].pos, *p2 = &w->control[2].pos;
            RwV3d a, b;

            t = w->t;
            u = 1.0f - t;  /* nudge: pin */
            z1 = p1->z;
            x1 = p1->x;
            y1 = p1->y;
            x2 = p2->x;
            az = u * z1;
            a.z = az;
            ax = u * x1;
            ay = u * y1;
            asm volatile("" ::: "$f0");  /* nudge: schedule */
            bx = t * x2;
            a.x = ax;
            a.y = ay;
            px = ax + bx;
            /* nudge: the tied asm emits no instruction and keeps the y/z loads late. */
            asm volatile("" : "=m"(a) : "0"(a));
            y2 = p2->y;
            z2 = p2->z;
            by = t * y2;
            asm volatile("" : : "f"(px));  /* nudge */
            p.x = px;
            asm volatile("" : : "f"(z1));  /* nudge: priority */
            bz = t * z2;
            b.x = bx;
            py = ay + by;
            p.y = py;
            b.y = by;
            pz = az + bz;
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
        { register float py asm("$f6"), pz asm("$f4"), px2 asm("$f1");
          register float dy2 asm("$f5"), dz2 asm("$f7");
          float dx = diff.x, dy = diff.y, dz = diff.z;
          px2 = p.x; py = p.y; pz = p.z;
          dy2 = dy * dy; dz2 = dz * dz;
          { register float acc asm("$f20");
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
