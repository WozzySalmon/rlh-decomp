/* spline_param_midpoint 0x1d7338: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * The parameter halfway between the walker's and `p`, the short way round on a looping spline. */
#include "spline.h"

float spline_param_midpoint(SplineWalker *w, float p)
{
    if (w->looped) {
        float t = w->t;
        float here = t + (float)w->segment;
        float n = (float)w->segments;

        if (fpu_abs(here - p) <= n * 0.5f)
            return (here + p) * 0.5f;
        return ((here + p) + n) * 0.5f - n;
    }
    return (p + (w->t + (float)w->segment)) * 0.5f;
}
