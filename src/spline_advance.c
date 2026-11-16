/* spline_advance 0x1d8e10: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Moves the walker's segment share by `step`; past either end of the segment it seeks the spline to the new
 * parameter. */
#include "spline.h"

void spline_advance(SplineWalker *w, float step)
{
    float t = w->t + step;

    w->t = t;
    if (t < 0.0f || 1.0f <= t)
        spline_seek(w, t + (float)w->segment);
}
