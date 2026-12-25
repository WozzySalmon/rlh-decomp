/* spline_seek 0x1d6e00: byte for byte the original's (match_check.py: MATCH, 2026-11-14, the clamped call is the
 * then arm (if (count < 4 || !looped)), so its sibling jump lands at +0x20 and the wrapped one at +0x28, as the
 * original's; the condition is the old one's negation).
 * Moves the walker to spline parameter `param`: wrapped for a looped spline of four or more points, clamped
 * otherwise. The export range also holds the segment loaders, written below: spline_load_two_points,
 * spline_load_looped and spline_load_open (these two MATCH since 2026-12-25). */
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

/* A spline's point record (0x20 bytes; the position and `joined` verified, the rest open). */
typedef struct SplinePointRecord {
    RwV3d position;              /* +0x00 */
    float one;                   /* +0x0c SplinePoint.one, 1.0 (verified layout) */
    int joined;                  /* +0x10 nonzero: the curve goes on through the neighbouring point, which is then the outer
                                  * control point (verified use; name inferred) */
    float seconds;               /* +0x14 SplinePoint.seconds, to the next point */
    char unknown_18[0x08];       /* +0x18 open */
} SplinePointRecord;
#define POINT(w, i) (&((SplinePointRecord *)(w)->spline->points)[i])

typedef struct { RwV3d v; float unused; } __attribute__((aligned(16))) PaddedVec;

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void add_vec3(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    float x = a->x + b->x;
    float y = a->y + b->y;
    float z = a->z + b->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ void sub_vec3(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ void scale_vec3(RwV3d *dst, RwV3d *a, float k)
{
    float x = a->x * k;
    float y = a->y * k;
    float z = a->z * k;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

/* spline_load_looped 0x1d6e78 (no export entry, as above). The four control points of a segment of a looped spline: p1
 * and p2 are the segment's two points. The outer two, p0 and p3, are the neighbouring points (round the loop) where the
 * point is joined, else half the step from p1 to p2 further out (verified from the words). */
void spline_load_looped(SplineWalker *w)
{
    PaddedVec outer, half, step;
    int i = w->segment;
    int n = w->segments;
    int next;

    copy_vec3(&w->control[1].pos, &POINT(w, i)->position);
    next = (i + 1) % n;
    copy_vec3(&w->control[2].pos, &POINT(w, next)->position);
    if (!POINT(w, i)->joined) {
        sub_vec3(&step.v, &w->control[2].pos, &w->control[1].pos);
        scale_vec3(&half.v, &step.v, 0.5f);
        sub_vec3(&outer.v, &w->control[1].pos, &half.v);
        copy_vec3(&w->control[0].pos, &outer.v);
    } else if (i == 0) {
        copy_vec3(&w->control[0].pos, &POINT(w, n - 1)->position);
    } else {
        copy_vec3(&w->control[0].pos, &(POINT(w, i) - 1)->position);
    }
    if (!POINT(w, next)->joined) {
        sub_vec3(&step.v, &w->control[2].pos, &w->control[1].pos);
        scale_vec3(&half.v, &step.v, 0.5f);
        add_vec3(&outer.v, &w->control[2].pos, &half.v);
        copy_vec3(&w->control[3].pos, &outer.v);
    } else if (next == n - 1) {
        copy_vec3(&w->control[3].pos, &POINT(w, 0)->position);
    } else {
        copy_vec3(&w->control[3].pos, &(POINT(w, next) + 1)->position);
    }
}

/* spline_load_open 0x1d70b0 (no export entry, as above). The same for a spline with two ends, whose first and last
 * points have no neighbour further out (verified from the words). */
void spline_load_open(SplineWalker *w)
{
    PaddedVec outer, half, step;
    int i = w->segment;
    int next;

    copy_vec3(&w->control[1].pos, &POINT(w, i)->position);
    next = i + 1;
    copy_vec3(&w->control[2].pos, &(POINT(w, i) + 1)->position);
    if (i == 0 || !POINT(w, i)->joined) {
        sub_vec3(&step.v, &w->control[2].pos, &w->control[1].pos);
        scale_vec3(&half.v, &step.v, 0.5f);
        sub_vec3(&outer.v, &w->control[1].pos, &half.v);
        copy_vec3(&w->control[0].pos, &outer.v);
    } else {
        copy_vec3(&w->control[0].pos, &(POINT(w, i) - 1)->position);
    }
    if (next == w->segments || !POINT(w, next)->joined) {
        sub_vec3(&step.v, &w->control[2].pos, &w->control[1].pos);
        scale_vec3(&half.v, &step.v, 0.5f);
        add_vec3(&outer.v, &w->control[2].pos, &half.v);
        copy_vec3(&w->control[3].pos, &outer.v);
    } else {
        copy_vec3(&w->control[3].pos, &(POINT(w, next) + 1)->position);
    }
}
