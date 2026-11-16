/* spline_seek_wrapped 0x1d6cb0: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Moves a looping spline's walker to parameter `param`, wrapped into 0..segments, and loads that segment. */
#include "spline.h"

void spline_seek_wrapped(SplineWalker *w, float param)
{
    int n;
    float whole;

    if (param < 0.0f) {
        float back = -param;

        n = w->segments;
        whole = (float)n;
        back -= (float)((int)back / n * n);
        param = whole - back;
    } else {
        n = w->segments;
        if ((float)n <= param)
            param -= (float)((int)param / n * n);
    }
    w->segment = (int)param;
    w->t = param - (float)(int)param;
    spline_load_segment(w);
}
