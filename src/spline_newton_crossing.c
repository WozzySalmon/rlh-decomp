/* spline_newton_crossing 0x1d7bd0: byte for byte the original's (match_check.py: MATCH, 2026-11-22).
 * Up to ten Newton steps along the walker's spline toward where its distance to the target equals the radius;
 * stops when a step is shorter than `tolerance`. */
#include "spline.h"
#include "system.h"

static __inline__ void vec_scale(RwV3d *out, float s, const RwV3d *v)
{
    float x = s * v->x;
    float y = s * v->y;
    float z = s * v->z;
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void vec_add(RwV3d *out, const RwV3d *a, const RwV3d *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void vec_sub(RwV3d *out, const RwV3d *a, const RwV3d *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;
    out->x = x;
    out->y = y;
    out->z = z;
}

void spline_newton_crossing(SplineWalker *w, float tolerance)
{
    int i = 0;

    do {
        RwV3d diff, p;
        float dot, step;
        double length;

        if (w->spline->count == 2) {
            RwV3d a, b;
            float t = w->t;
            vec_scale(&a, 1.0f - t, &w->control[1].pos);
            vec_scale(&b, t, &w->control[2].pos);
            vec_add(&p, &a, &b);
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
            vec_sub(&p, &w->control[2].pos, &w->control[1].pos);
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
