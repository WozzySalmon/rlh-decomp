/* path_spline_nearest_on_segment 0x1937e0: byte for byte the original's (match_check.py: MATCH, 2026-11-10,
 * adopted).
 * On the walker's current segment: when the segment's nearest point to the target is at least the radius away (its
 * squared distance reaches the walker's radius2, +0x78), seeks to that point; otherwise seeks to where the segment
 * crosses the radius, if it does (verified). */
#include "path.h"

void path_spline_nearest_on_segment(SplineWalker *w)
{
    float share;

    if (w->radius2 <= segment_nearest_point(w, &share)) {
        spline_seek(w, (float)w->segment + share);
    } else if (segment_radius_crossing(w, &share) == 1) {
        spline_seek(w, (float)w->segment + share);
    }
}
