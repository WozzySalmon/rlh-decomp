/* spline_halley_nearest 0x1d7e40: byte for byte the original's (match_check.py: MATCH, 2026-11-17, the blend keeps its three a products and the a.z store in temporaries, with two empty asm barriers holding the a.z store ahead of the b.x product and the two late point loads behind the p.x sum, and pins on its six loaded values).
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
            /* nudge: these pins give the blend's loaded and blended values the original's float registers. */
            register float t asm("$f3");
            register float y asm("$f0");
            register float z asm("$f6");
            register float x asm("$f2");
            register float w2x asm("$f5");
            register float w2y asm("$f0");
            register float w2z asm("$f4");
            float ax, ay, az, bx, px;
            RwV3d *p1 = &w->control[1].pos, *p2 = &w->control[2].pos;

            t = w->t;
            u = 1.0f - t;
            z = p1->z;
            x = p1->x;
            y = p1->y;
            w2x = p2->x;
            ax = u * x;
            ay = u * y;
            az = u * z;
            a.z = az;
            /* nudge: keep this store ahead of the b.x product, as in the original's schedule. */
            asm volatile("" : : "m"(a.z));
            bx = t * w2x;
            a.x = ax;
            a.y = ay;
            px = a.x + bx;
            /* nudge: hold the late point loads and the a stores behind this sum. */
            asm volatile("" : : "m"(p2->y), "m"(p2->z), "m"(a.x), "m"(a.y), "m"(a.z));
            w2y = p2->y;
            w2z = p2->z;
            b.y = t * w2y;
            b.z = t * w2z;
            p.x = px;
            b.x = bx;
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
