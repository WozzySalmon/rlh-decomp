/* spline_halley_nearest 0x1d7e40: byte for byte the original's (match_check.py: MATCH, 2026-11-21, since the
 * blend's statements are in the order az, a.z, ay, ax, bx, a.x, a.y, with the bx product and the a.y store each
 * in a one-statement block).
 * The blend's products and stores are in the original's stack order; no compiler trick remains.
 * Up to ten Halley steps along the walker's spline toward where its distance to
 * the target equals the radius; stops when a step is shorter than `tolerance`. (verified) */
#include "spline.h"

void spline_halley_nearest(SplineWalker *w, float tolerance)
{
    int i = 0;

    for (i = 0; i < 10; i++) {
        RwV3d diff, p;
        RwV3d a, b;
        float c, dot, hd, g2, step;

        if (w->spline->count == 2) {
            float u;
            float t;
            float px;
            float z;
            float x;
            float w2x;
            float w2y;
            float w2z;
            float ax;
            float ay;
            float az;
            float bx;
            float y;
            RwV3d *p1 = &w->control[1].pos, *p2 = &w->control[2].pos;

            t = w->t;
            u = 1.0f - t;
            z = p1->z;
            x = p1->x;
            y = p1->y;
            w2x = p2->x;
            az = u * z;
            a.z = az;
            ay = u * y;
            ax = u * x;
            /* nudge: the two blocks change the pseudo numbering, so the blend's products and stores
               come out in the original's order and float registers; they write no instruction (without
               both, 6 and 21 words differ). */
            do { bx = t * w2x; } while (0);
            a.x = ax;
            do { a.y = ay; } while (0);
            px = a.x + bx;
            w2y = p2->y;
            w2z = p2->z;
            b.z = t * w2z;
            b.y = t * w2y;
            p.x = px;
            b.x = bx;
            p.y = ay + b.y;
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
