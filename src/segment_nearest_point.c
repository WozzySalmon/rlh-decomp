/* segment_nearest_point 0x1d8378: byte for byte the original's (match_check.py: MATCH, 2026-11-16, since the three
 * difference vectors are computed by a file-local inline that computes all three differences before storing any,
 * as spline_bisect_outside's vec_sub does, and the segment's share uses the same scale and dot inlines as
 * spline_polyline_nearest).
 * The nearest point to the walker's target
 * on the straight segment from control[1] to control[2]. *share gets its
 * share along the segment (0 before the start, 1 past the end); the
 * squared distance to the target is returned (verified). */
#include "spline.h"

/* p . q, the first two terms added before the third (the original's order:
 * verified). */
static __inline__ float v3_dot(RwV3d *p, RwV3d *q)
{
    return (p->x * q->x + p->y * q->y) + p->z * q->z;
}

float segment_nearest_point(SplineWalker *w, float *share)
{
    RwV3d pa, pb, d, r, t;
    float along;

    sub_vec3(&pa, &w->target, &w->control[1].pos);
    sub_vec3(&pb, &w->target, &w->control[2].pos);
    sub_vec3(&d, &w->control[2].pos, &w->control[1].pos);
    along = v3_dot(&pa, &d);
    if (0.0f <= along) {
        if (v3_dot(&pb, &d) <= 0.0f) {
            float s = along / v3_dot(&d, &d);

            *share = s;
            times_vec3_each(&t, &d, s);
            sub_vec3(&r, &pa, &t);
            return v3_dot(&r, &r);
        }
        *share = 1.0f;
        return v3_dot(&pb, &pb);
    }
    *share = 0.0f;
    return v3_dot(&pa, &pa);
}
