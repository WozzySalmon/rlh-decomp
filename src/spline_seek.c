/* spline_seek 0x1d6e00: moves the walker to spline parameter `param`: wrapped for a looped spline of four or more points, clamped otherwise. The export range also holds the segment loaders (spline_load_two_points, spline_load_looped, spline_load_open: merged routines, declared in spline.h). */
#include "spline.h"

void spline_seek(SplineWalker *w, float param)
{
    if (w->spline->count >= 4 && w->looped)
        spline_seek_wrapped(w, param);
    else
        spline_seek_clamped(w, param);
}
