/* spline_load_segment 0x1d7288: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the calls
 * are all tail calls once the kind tests sit inside one if (count >= 2) block, each arm's call the last statement
 * so GCC jumps to it instead of calling and returning).
 * Loads the walker's current segment's control points, by the spline's kind (under two points nothing). */
#include "spline.h"

void spline_load_segment(SplineWalker *w)
{
    unsigned int count = w->spline->count;

    if (count >= 2) {
        if (count == 2)
            spline_load_two_points(w);
        else if (count == 3)
            spline_load_open(w);
        else if (w->looped)
            spline_load_looped(w);
        else
            spline_load_open(w);
    }
}
