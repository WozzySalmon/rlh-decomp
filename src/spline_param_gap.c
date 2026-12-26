/* spline_param_gap 0x1d72e8: How far the walker's parameter is from `p`, the short way round on a looping spline.
 * Written this way to match: __builtin_fabsf (a plain abs.s the scheduler can move into the branch delay slot)
 * replaces the inline-asm fpu_abs. */
#include "spline.h"

float spline_param_gap(SplineWalker *w, float p)
{
    float gap = __builtin_fabsf(w->t + (float)w->segment - p);

    if (w->looped) {
        float n = (float)w->segments;

        if (n * 0.5f < gap)
            gap = n - gap;
    }
    return gap;
}
