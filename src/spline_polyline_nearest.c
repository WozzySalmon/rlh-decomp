/* spline_polyline_nearest 0x1d8688: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the
 * helpers are file-local inlines (vector subtract reads its first operand into named floats), the points' base is
 * read as w->spline->points at each use (not a local), and the nearest-on-segment distance is its own variable
 * (rd) apart from the end-point distance (d2)).
 * The parameter of the point nearest the target along the spline's control points taken as a polyline (looped if
 * the spline loops); the start (0) if none is nearer. (verified) */
#include "spline.h"

static __inline__ void v3_sub(RwV3d *o, RwV3d *p, RwV3d *q)
{
    float px = p->x, py = p->y, pz = p->z;
    o->x = px - q->x;
    o->y = py - q->y;
    o->z = pz - q->z;
}

static __inline__ void v3_set(RwV3d *o, RwV3d *p)
{
    o->x = p->x;
    o->y = p->y;
    o->z = p->z;
}

static __inline__ void v3_scale(RwV3d *o, RwV3d *p, float s)
{
    o->x = s * p->x;
    o->y = s * p->y;
    o->z = s * p->z;
}

static __inline__ float v3_dot(RwV3d *p, RwV3d *q)
{
    return (p->x * q->x + p->y * q->y) + p->z * q->z;
}

float spline_polyline_nearest(SplineWalker *w)
{
/* points are 0x20 bytes each, position first (verified) */
#define PT(i) ((RwV3d *)((char *)w->spline->points + (i) * 0x20))
    RwV3d prev, c, a, b, seg, r, t;
    float best, bestp = 0.0f;
    int i;

    v3_set(&prev, PT(0));
    v3_sub(&seg, &w->target, &prev);
    v3_set(&a, &seg);
    best = v3_dot(&seg, &seg);
    for (i = 1; i <= w->segments; i++) {
        float dot, d2;

        v3_set(&c, PT(i % w->spline->count));
        v3_sub(&b, &w->target, &c);
        v3_sub(&seg, &c, &prev);
        dot = v3_dot(&a, &seg);
        d2 = v3_dot(&b, &b);
        if (0.0f <= dot && v3_dot(&b, &seg) <= 0.0f) {
            float s = dot / v3_dot(&seg, &seg);
            float rd;

            v3_scale(&t, &seg, s);
            v3_sub(&r, &a, &t);
            rd = v3_dot(&r, &r);
            if (rd < best) {
                bestp = (float)(i - 1) + s;
                best = rd;
            }
        } else if (d2 < best) {
            bestp = (float)i;
            best = d2;
        }
        v3_set(&prev, &c);
        v3_set(&a, &b);
    }
    return bestp;
}
#undef PT
