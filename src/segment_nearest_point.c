/* segment_nearest_point 0x1d8378: The nearest point to the walker's target on the straight segment from control[1] to
 * control[2]. *share gets its share along the segment (0 before the start, 1 past the end); the squared distance to
 * the target is returned (verified).
 * Written this way to match: the three difference vectors are computed by a file-local inline that computes all three
 * differences before storing any, as spline_bisect_outside's vec_sub does, and the segment's share uses the same scale
 * and dot inlines as spline_polyline_nearest. */
#include "spline.h"

float segment_nearest_point(SplineWalker *w, float *share)
{
    RwV3d pa, pb, d, r, t;
    float along;

    sub_vec3(&pa, &w->target, &w->control[1].pos);
    sub_vec3(&pb, &w->target, &w->control[2].pos);
    sub_vec3(&d, &w->control[2].pos, &w->control[1].pos);
    along = dot_vec3(&pa, &d);
    if (0.0f <= along) {
        if (dot_vec3(&pb, &d) <= 0.0f) {
            float s = along / dot_vec3(&d, &d);

            *share = s;
            times_vec3_each(&t, &d, s);
            sub_vec3(&r, &pa, &t);
            return dot_vec3(&r, &r);
        }
        *share = 1.0f;
        return dot_vec3(&pb, &pb);
    }
    *share = 0.0f;
    return dot_vec3(&pa, &pa);
}
