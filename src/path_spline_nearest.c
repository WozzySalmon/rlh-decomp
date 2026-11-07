/* path_spline_nearest 0x193868: the point of camera spline `spline` nearest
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

void path_spline_nearest_on_segment(SplineWalker *w);   /* 0x1937e0 */
void spline_step_to_crossing(SplineWalker *w);           /* 0x1d7488 */

#define TOLERANCE 1e-4f   /* 0x38d1b717 */

/* the walker's point at t, by the spline's kind: a straight blend for two points */
static void walker_point(SplineWalker *w, RwV3d *out)
{
    if (w->spline->count == 2) {
        float u = 1.0f - w->t;
        RwV3d a, b;

        a.x = u * w->control[1].pos.x;
        a.y = u * w->control[1].pos.y;
        a.z = u * w->control[1].pos.z;
        b.x = w->t * w->control[2].pos.x;
        b.y = w->t * w->control[2].pos.y;
        b.z = w->t * w->control[2].pos.z;
        out->x = a.x + b.x;
        out->y = a.y + b.y;
        out->z = a.z + b.z;
    } else {
        spline_point(out, &w->control[0].pos, &w->control[1].pos, &w->control[2].pos, &w->control[3].pos, w->t);
    }
}

float path_spline_nearest(RwV3d *out, RwV3d *pos, int spline, RwV3d *tangent, float radius, float start)
{
    SplineWalker w;
    RwV3d cur, d, res;
    float dist2, dist2b;

    spline_walker_init(&w, &camera_spline_table[spline], pos, start, radius);
    if (w.spline->count == 2) {
        path_spline_nearest_on_segment(&w);
    } else {
        spline_point(&cur, &w.control[0].pos, &w.control[1].pos, &w.control[2].pos, &w.control[3].pos, w.t);
        d.x = w.target.x - cur.x;
        d.y = w.target.y - cur.y;
        d.z = w.target.z - cur.z;
        dist2 = d.x * d.x + d.y * d.y + d.z * d.z;
        if (w.radius2 + 1.0f < dist2) {
            spline_seek(&w, spline_polyline_nearest(&w));
            walker_point(&w, &cur);
            d.x = w.target.x - cur.x;
            d.y = w.target.y - cur.y;
            d.z = w.target.z - cur.z;
            dist2b = d.x * d.x + d.y * d.y + d.z * d.z;
            if (dist2 < dist2b)
                spline_seek(&w, w.from);
            else if (dist2b < w.radius2)
                spline_bisect_outside(&w, w.from, TOLERANCE);
        }
        spline_step_to_crossing(&w);
        if (w.reached == 0)
            spline_halley_nearest(&w, TOLERANCE);
        else
            spline_newton_crossing(&w, TOLERANCE);
    }
    walker_point(&w, &res);
    out->x = res.x;
    out->y = res.y;
    out->z = res.z;
    if (tangent != 0) {
        if (w.spline->count == 2) {
            res.x = w.control[2].pos.x - w.control[1].pos.x;
            res.y = w.control[2].pos.y - w.control[1].pos.y;
            res.z = w.control[2].pos.z - w.control[1].pos.z;
        } else {
            spline_tangent(&res, &w.control[0].pos, &w.control[1].pos, &w.control[2].pos, &w.control[3].pos, w.t);
        }
        tangent->x = res.x;
        tangent->y = res.y;
        tangent->z = res.z;
    }
    return w.t + (float)w.segment;
}
