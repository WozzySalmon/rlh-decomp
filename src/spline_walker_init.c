/* spline_walker_init 0x1d73b8: sets a walker on a spline at parameter `from`, with a target point and radius to
 * find. */
#include "spline.h"

void spline_walker_init(SplineWalker *w, Spline *spline, RwV3d *target, float from, float radius)
{
    w->spline = spline;
    if (spline->count < 4)
        w->looped = 0;
    else
        w->looped = spline->flags & 1;
    if (w->looped)
        w->segments = spline->count;
    else
        w->segments = spline->count - 1;
    spline_seek(w, from);
    w->radius = radius;
    w->from = from;
    w->reached = 0;
    w->target = *target;
    w->radius2 = w->radius * w->radius;
}
