/* spline_load_segment 0x1d7288: loads the walker's current segment's control points, by the spline's kind (under two points nothing). */
#include "spline.h"

void spline_load_segment(SplineWalker *w)
{
    unsigned int count = w->spline->count;

    if (count < 2)
        return;
    if (count == 2) {
        spline_load_two_points(w);
        return;
    }
    if (count == 3) {
        spline_load_open(w);
        return;
    }
    if (w->looped)
        spline_load_looped(w);
    else
        spline_load_open(w);
}
