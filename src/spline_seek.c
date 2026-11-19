/* spline_seek 0x1d6e00: byte for byte the original's (match_check.py: MATCH, 2026-11-14, the clamped call is the
 * then arm (if (count < 4 || !looped)), so its sibling jump lands at +0x20 and the wrapped one at +0x28, as the
 * original's; the condition is the old one's negation).
 * Moves the walker to spline parameter `param`: wrapped for a looped spline of four or more points, clamped
 * otherwise. The export range also holds the segment loaders: spline_load_two_points, written below, then
 * spline_load_looped and spline_load_open (not written yet: research/hidden-functions.md). */
#include "spline.h"

void spline_seek(SplineWalker *w, float param)
{
    if (w->spline->count < 4 || !w->looped)
        spline_seek_clamped(w, param);
    else
        spline_seek_wrapped(w, param);
}

/* A spline point's position: the points are 0x20 bytes each, position first (spline.h). */
#define SPLINE_POINT(points, i) ((RwV3d *)((char *)(points) + (i) * 0x20))

/* spline_load_two_points 0x1d6e30 (no export entry: the export folds it into spline_seek's range, so it is
 * written here, after it, and compared as part of it). spline_load_segment's case for a two-point spline: the
 * segment's middle control points p1 and p2 are the spline's two points (verified from the words). */
void spline_load_two_points(SplineWalker *w)
{
    void *points = w->spline->points;
    RwV3d *p1 = &w->control[1].pos;
    RwV3d *p2 = &w->control[2].pos;
    RwV3d *a = SPLINE_POINT(points, 0);
    RwV3d *b = SPLINE_POINT(points, 1);

    p1->x = a->x;
    p1->y = a->y;
    p1->z = a->z;
    p2->x = b->x;
    p2->y = b->y;
    p2->z = b->z;
}
