/* spline_param_gap 0x1d72e8: how far the walker's parameter is from `p`, the short way round on a looping spline. */
#include "spline.h"

float spline_param_gap(SplineWalker *w, float p)
{
    float gap = fpu_abs(w->t + (float)w->segment - p);

    if (w->looped) {
        float n = (float)w->segments;

        if (n * 0.5f < gap)
            gap = n - gap;
    }
    return gap;
}
