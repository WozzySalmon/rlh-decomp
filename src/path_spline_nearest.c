/* path_spline_nearest 0x193868: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the point
 * and the difference are one inline over the walker pointer, so the walker's address is the value kept across the
 * point's call (its target read off s2) and the point's address folds into sp at both points, the blend's a/b
 * terms are two inlined vectors whose slot frees for the last blend, and the last blend keeps its a terms in the
 * slot the search left the point).
 * The point of camera spline `spline` nearest
 * `pos`, searched from parameter `start` within `radius`. Starts a spline
 * walker at `start`; a two-point spline is handled by
 * path_spline_nearest_on_segment, otherwise the walker is moved to the
 * nearest polyline point when the current point is farther than the radius
 * (+ 1), then stepped to the crossing and refined by Newton's or Halley's
 * method (tolerance 1e-4). Writes the point to *out and, if `tangent` is
 * not 0, the spline's tangent there; returns segment + t (the spline
 * parameter). Written from the disassembly; roles inferred. */
#include "path.h"
#include "spline.h"

#define TOLERANCE 1e-4f

/* out = a - b, with all three differences computed before any is stored. */
static __inline__ void vec_sub(RwV3d *out, RwV3d *a, RwV3d *b)
{
    float tx = a->x - b->x;
    float ty = a->y - b->y;
    float tz = a->z - b->z;

    out->x = tx;
    out->y = ty;
    out->z = tz;
}

/* The walker's blend for two points, with its points held as pointers. */
static __inline__ void nearest_walker_point(SplineWalker *w, RwV3d *out)
{
    if (w->spline->count == 2) {
        float u, y, z, x, w2x, w2y, w2z, t;
        RwV3d a, b;
        RwV3d *p1 = &w->control[1].pos, *p2 = &w->control[2].pos;

        t = w->t;
        u = 1.0f - t;
        y = p1->y;
        z = p1->z;
        x = p1->x;
        w2x = p2->x;
        a.x = u * x;
        a.y = u * y;
        a.z = u * z;
        w2y = p2->y;
        w2z = p2->z;
        b.y = t * w2y;
        b.z = t * w2z;
        b.x = t * w2x;
        out->x = a.x + b.x;
        out->y = a.y + b.y;
        out->z = a.z + b.z;
    } else {
        spline_point(out, &w->control[0].pos, &w->control[1].pos,
                     &w->control[2].pos, &w->control[3].pos, w->t);
    }
}

/* The walker's blend for two points, its a terms in the caller's vector: the last point's
 * blend keeps them where the search left the point (the original stores them at 0x90(sp),
 * the point's own slot, and its b terms at 0xa0(sp): verified). */
static __inline__ void nearest_walker_blend_into(SplineWalker *w, RwV3d *a, RwV3d *out)
{
    float u, y, z, x, w2x, w2y, w2z, t;
    RwV3d b;
    RwV3d *p1 = &w->control[1].pos, *p2 = &w->control[2].pos;

    t = w->t;
    u = 1.0f - t;
    y = p1->y;
    z = p1->z;
    x = p1->x;
    w2x = p2->x;
    a->x = u * x;
    a->y = u * y;
    a->z = u * z;
    w2y = p2->y;
    w2z = p2->z;
    b.y = t * w2y;
    b.z = t * w2z;
    b.x = t * w2x;
    out->x = a->x + b.x;
    out->y = a->y + b.y;
    out->z = a->z + b.z;
}

/* The walker's point into `out` for the caller's final point, the blend's a terms into `a`. */
static __inline__ void nearest_walker_point_last(SplineWalker *w, RwV3d *a, RwV3d *out)
{
    if (w->spline->count == 2)
        nearest_walker_blend_into(w, a, out);
    else
        spline_point(out, &w->control[0].pos, &w->control[1].pos,
                     &w->control[2].pos, &w->control[3].pos, w->t);
}

/* The walker's point into `p`, then the distance vector from the target into `out`. The
 * walker is taken by pointer so its address is one value across the point's call (the
 * original's differences read the target off a base register: verified). */
static __inline__ void nearest_point_diff(SplineWalker *w, RwV3d *p, RwV3d *out)
{
    nearest_walker_point(w, p);
    vec_sub(out, &w->target, p);
}

/* The tangent's two-point difference (c2 - c1), computed z, y, x and stored that way. */
static __inline__ void tangent_point(SplineWalker *w, RwV3d *out)
{
    RwV3d *p1 = &w->control[1].pos, *p2 = &w->control[2].pos;
    float y = p2->y - p1->y;
    float z = p2->z - p1->z;
    float x = p2->x - p1->x;

    out->z = z;
    out->y = y;
    out->x = x;
}

float path_spline_nearest(RwV3d *out, RwV3d *pos, int spline, RwV3d *tangent, float radius, float start)
{
    SplineWalker w;
    RwV3d d, cur;
    RwV3d *p1, *p2;
    float dist2, dist2b;

    spline_walker_init(&w, &camera_spline_table[spline], pos, start, radius);
    if (w.spline->count == 2) {
        path_spline_nearest_on_segment(&w);
    } else {
        nearest_point_diff(&w, &cur, &d);
        dist2 = d.x * d.x + d.y * d.y + d.z * d.z;
        if (w.radius2 + 1.0f < dist2) {


            spline_seek(&w, spline_polyline_nearest(&w));
            nearest_point_diff(&w, &cur, &d);
            dist2b = d.x * d.x + d.y * d.y + d.z * d.z;
            if (dist2 < dist2b)
                spline_seek(&w, w.from);
            else if (dist2b < w.radius2)
                spline_bisect_outside(&w, w.from, TOLERANCE);
        }
        spline_step_to_crossing(&w);
        if (w.reached != 0)
            spline_newton_crossing(&w, TOLERANCE);
        else
            spline_halley_nearest(&w, TOLERANCE);
    }
    p1 = &w.control[1].pos;
    p2 = &w.control[2].pos;
    nearest_walker_point_last(&w, &cur, &d);
    out->x = d.x;
    out->y = d.y;
    out->z = d.z;
    if (tangent != 0) {
        if (w.spline->count == 2)
            tangent_point(&w, &d);
        else
            spline_tangent(&d, &w.control[0].pos, p1, p2, &w.control[3].pos, w.t);
        tangent->x = d.x;
        tangent->y = d.y;
        tangent->z = d.z;
    }
    return w.t + (float)w.segment;
}
