/* spline_walker_init 0x1d73b8: byte for byte the original's (match_check.py: MATCH, 2026-11-16, its count and
 * flags reads go through w->spline after each store, and the target copy is written through a pointer so its
 * stores use one address and the radius2 multiply reloads w->radius).
 * Sets a walker on a spline at parameter `from`, with a target point and radius to
 * find. */
#include "spline.h"

void spline_walker_init(SplineWalker *w, Spline *spline, RwV3d *target, float from, float radius)
{
    w->spline = spline;
    if (spline->count < 4)
        w->looped = 0;
    else
        w->looped = spline->flags & 1;
    /* through w->spline: the original re-reads the walker's spline (and the count and flags after each store) */
    if (w->looped)
        w->segments = w->spline->count;
    else
        w->segments = w->spline->count - 1;
    spline_seek(w, from);
    w->radius = radius;
    w->from = from;
    w->reached = 0;
    /* the copy through a pointer: the original's three stores go 0(base), 4(base), 8(base) off one address, which
     * also keeps it from forwarding the radius store into the radius2 multiply below (verified) */
    {
        RwV3d *t = &w->target;

        t->x = target->x;
        t->y = target->y;
        t->z = target->z;
    }
    w->radius2 = w->radius * w->radius;
}
