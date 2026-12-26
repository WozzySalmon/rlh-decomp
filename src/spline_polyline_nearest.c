/* spline_polyline_nearest 0x1d8688: The parameter of the point nearest the target along the spline's control points
 * taken as a polyline (looped if the spline loops); the start (0) if none is nearer. (verified)
 * Written this way to match: the helpers are file-local inlines (vector subtract reads its first operand into named
 * floats), the points' base is read as w->spline->points at each use (not a local), and the nearest-on-segment
 * distance is its own variable (rd) apart from the end-point distance (d2). */
#include "spline.h"

static __inline__ void v3_sub(RwV3d *o, RwV3d *p, RwV3d *q)
{
    float px = p->x, py = p->y, pz = p->z;
    o->x = px - q->x;
    o->y = py - q->y;
    o->z = pz - q->z;
}

float spline_polyline_nearest(SplineWalker *w)
{
/* points are 0x20 bytes each, position first (verified) */
#define PT(i) ((RwV3d *)((char *)w->spline->points + (i) * 0x20))
    RwV3d prev, c, a, b, seg, r, t;
    float best, bestp = 0.0f;
    int i;

    copy_vec3(&prev, PT(0));
    v3_sub(&seg, &w->target, &prev);
    copy_vec3(&a, &seg);
    best = dot_vec3(&seg, &seg);
    for (i = 1; i <= w->segments; i++) {
        float dot, d2;

        copy_vec3(&c, PT(i % w->spline->count));
        v3_sub(&b, &w->target, &c);
        v3_sub(&seg, &c, &prev);
        dot = dot_vec3(&a, &seg);
        d2 = dot_vec3(&b, &b);
        if (0.0f <= dot && dot_vec3(&b, &seg) <= 0.0f) {
            float s = dot / dot_vec3(&seg, &seg);
            float rd;

            times_vec3_each(&t, &seg, s);
            v3_sub(&r, &a, &t);
            rd = dot_vec3(&r, &r);
            if (rd < best) {
                bestp = (float)(i - 1) + s;
                best = rd;
            }
        } else if (d2 < best) {
            bestp = (float)i;
            best = d2;
        }
        copy_vec3(&prev, &c);
        copy_vec3(&a, &b);
    }
    return bestp;
}
#undef PT
