/* path_spline_nearest 0x193868: UNCHECKED (match_check.py: NO MATCH, 114 word(s) differ, ours 260 words, original 260;
 * the point address stays in s3 where the original holds &w, the two differences use different target bases and
 * float schedules, and the final blend stores its a/b temporaries 16 bytes higher).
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

/* The tangent's two-point difference, computed z, y, x and stored that way. */
static __inline__ void tangent_sub(RwV3d *out, RwV3d *a, RwV3d *b)
{
    float z = a->z - b->z;
    float y = a->y - b->y;
    float x = a->x - b->x;

    out->z = z;
    out->y = y;
    out->x = x;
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
        a.z = u * z;
        a.y = u * y;
        a.x = u * x;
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

static __inline__ void nearest_walker_point_out(SplineWalker *w, RwV3d *out)
{
    if (w->spline->count == 2) {
        float u, y, z, x, w2x, w2y, w2z, t;
        RwV3d b, a;
        RwV3d *p1 = &w->control[1].pos, *p2 = &w->control[2].pos;

        t = w->t;
        u = 1.0f - t;
        y = p1->y;
        z = p1->z;
        x = p1->x;
        w2x = p2->x;
        a.z = u * z;
        a.y = u * y;
        a.x = u * x;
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

float path_spline_nearest(RwV3d *out, RwV3d *pos, int spline, RwV3d *tangent, float radius, float start)
{
    SplineWalker w;
    RwV3d d, cur;
    RwV3d *p0, *p1, *p2, *p3;
    float dist2, dist2b;

    spline_walker_init(&w, &camera_spline_table[spline], pos, start, radius);
    if (w.spline->count == 2) {
        path_spline_nearest_on_segment(&w);
    } else {
        spline_point(&cur, &w.control[0].pos, &w.control[1].pos, &w.control[2].pos, &w.control[3].pos, w.t);
        vec_sub(&d, &w.target, &cur);
        dist2 = d.x * d.x + d.y * d.y + d.z * d.z;
        if (w.radius2 + 1.0f < dist2) {


            spline_seek(&w, spline_polyline_nearest(&w));
            nearest_walker_point(&w, &cur);
            vec_sub(&d, &w.target, &cur);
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
    p0 = &w.control[0].pos;
    p1 = &w.control[1].pos;
    p2 = &w.control[2].pos;
    p3 = &w.control[3].pos;

    nearest_walker_point_out(&w, &d);
    out->x = d.x;
    out->y = d.y;
    out->z = d.z;
    if (tangent != 0) {
        if (w.spline->count == 2)
            tangent_sub(&d, &w.control[2].pos, &w.control[1].pos);
        else
            spline_tangent(&d, p0, p1, p2, p3, w.t);
        tangent->x = d.x;
        tangent->y = d.y;
        tangent->z = d.z;
    }
    return w.t + (float)w.segment;
}
