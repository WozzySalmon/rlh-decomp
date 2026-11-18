/* path_spline_segment_points 0x193600: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the
 * loop and else arms swap in the tail).
 * The four points around the segment
 * starting at point i (previous, this, next, after), wrapping when the
 * spline loops and clamping when it doesn't (verified). A point with a
 * nonzero segment type steps the previous/after index by one more. */
#include "path.h"

void path_spline_segment_points(Spline *spline, int i, SplinePoint **prev, SplinePoint **cur, SplinePoint **next, SplinePoint **after)
{
    SplinePoint *pts = spline->points;
    unsigned int count;
    int idx;
    SplinePoint *here;
    SplinePoint *p;

    idx = i;
    here = &pts[idx];
    { int j; j = idx; if (here->type) j--; idx = j; }
    *cur = here;
    if (idx < 0) {
        idx++;
        if (spline->flags & 1)
            idx = spline->count - 1;
    }
    count = spline->count;
    *prev = &pts[idx];
    idx = i + 1;
    if (idx == count)
        idx = (spline->flags & 1) ? 0 : i;
    *next = &pts[idx];
    if (pts[idx].type)
        idx++;
    if (idx == count) {
        if (spline->flags & 1)
            idx = 0;
        else
            idx--;
    }
    p = &pts[idx];
    *after = p;
}
