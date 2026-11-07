/* path_spline_walk 0x193c78: the point at `*time` seconds into segment
 * `*index` of camera spline `spline`, then steps the time on by 1/30 and
 * the index at a segment's end. Returns 0 when the walk wrapped past the
 * last point (or the segment is a single point), else 1 (verified). */
#include "path.h"

int path_spline_walk(RwV3d *out, int spline, int *index, float *time)
{
    Spline *s = &camera_spline_table[spline];
    SplinePoint *p0, *p1, *p2, *p3;
    int i = *index, wrapped = 0;
    float t = *time, seconds;

    path_spline_segment_points(s, i, &p0, &p1, &p2, &p3);
    if (p2 == p1) {
        *out = p2->pos;
        return 0;
    }
    seconds = ((SplinePoint *)s->points)[i].seconds;
    catmull_rom_point(out, p0, p1, p2, p3, t / seconds);
    t += 0.033333335f;
    if (seconds < t) {
        i++;
        t -= seconds;
        wrapped = (i == s->count);
        if (wrapped)
            i = 0;
    }
    *index = i;
    *time = t;
    return !wrapped;
}
