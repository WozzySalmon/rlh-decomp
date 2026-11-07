/* path_spline_nearest_point_index 0x1936b0: the index (as a float) of the
 * point of camera spline `spline` nearest `pos`, the first of equals;
 * copies that point to `out` if given (verified). */
#include "path.h"

float path_spline_nearest_point_index(RwV3d *pos, int spline, RwV3d *out)
{
    Spline *s = &camera_spline_table[spline];
    SplinePoint *pts = s->points;
    float best = 999999.875f;
    int best_index = 0, i;
    float d;

    for (i = 0; i < s->count; i++) {
        d = vu0_distance(&pts[i].pos, pos);
        if (d < best) {
            best = d;
            best_index = i;
        }
    }
    if (out)
        *out = pts[best_index].pos;
    return (float)best_index;
}
