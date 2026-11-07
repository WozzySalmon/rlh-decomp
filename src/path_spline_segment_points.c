/* path_spline_segment_points 0x193600: the four points around the segment
 * starting at point i (previous, this, next, after), wrapping when the
 * spline loops and clamping when it doesn't (verified). A point with a
 * nonzero segment type steps the previous/after index by one more. */
#include "path.h"

void path_spline_segment_points(Spline *spline, int i, SplinePoint **prev, SplinePoint **cur, SplinePoint **next, SplinePoint **after)
{
    SplinePoint *pts = spline->points;
    unsigned int count;
    int k, n, a;

    k = i;
    if (pts[i].type)
        k = i - 1;
    *cur = &pts[i];
    if (k < 0)
        k = (spline->flags & 1) ? spline->count - 1 : 0;
    count = spline->count;
    *prev = &pts[k];
    n = i + 1;
    if (n == count)
        n = (spline->flags & 1) ? 0 : i;
    *next = &pts[n];
    a = n;
    if (pts[n].type)
        a = n + 1;
    if (a == count) {
        a = count - 1;
        if (spline->flags & 1)
            a = 0;
    }
    *after = &pts[a];
}
