/* spline_seek_clamped 0x1d6d88: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Moves a non-looping spline's walker to parameter `param`, held within 0..segments (just under the end), and
 * loads that segment. */
#include "spline.h"

void spline_seek_clamped(SplineWalker *w, float param)
{
    if (param < 0.0f) {
        param = 0.0f;
    } else {
        float n = (float)w->segments;

        if (n <= param)
            param = n - 0.00001f;
    }
    w->segment = (int)param;
    w->t = param - (float)(int)param;
    spline_load_segment(w);
}
