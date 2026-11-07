/* spline_bisect_outside 0x1d80f0: up to ten bisections between the walker's parameter and `param` (to where the spline is inside the radius of the target), leaving the walker at the last parameter still outside it; stops when the two are within `tolerance`. (verified) */
#include "spline.h"

void spline_bisect_outside(SplineWalker *w, float param, float tolerance)
{
    SplineWalker probe;   /* a copy of the walker's first 0x60 bytes (verified), the pad words not copied */
    int i = 0;
    int k;

    probe.spline = w->spline;
    for (k = 0; k < 4; k++) {
        probe.control[k].pos.x = w->control[k].pos.x;
        probe.control[k].pos.y = w->control[k].pos.y;
        probe.control[k].pos.z = w->control[k].pos.z;
    }
    probe.t = w->t;
    probe.segment = w->segment;
    probe.segments = w->segments;
    probe.looped = w->looped;
    do {
        float mid = spline_param_midpoint(w, param);
        RwV3d p, d;

        spline_seek(&probe, mid);
        if (probe.spline->count == 2) {
            float t = probe.t;
            float u = 1.0f - t;
            RwV3d *p1 = &probe.control[1].pos, *p2 = &probe.control[2].pos;

            p.x = u * p1->x + t * p2->x;
            p.y = u * p1->y + t * p2->y;
            p.z = u * p1->z + t * p2->z;
        } else {
            spline_point(&p, &probe.control[0].pos, &probe.control[1].pos, &probe.control[2].pos, &probe.control[3].pos, probe.t);
        }
        d.x = w->target.x - p.x;
        d.y = w->target.y - p.y;
        d.z = w->target.z - p.z;
        if (w->radius2 <= (d.x * d.x + d.y * d.y) + d.z * d.z)
            param = mid;
        else
            spline_seek(w, mid);
        i++;
        if (spline_param_gap(w, param) <= tolerance)
            i = 10;
    } while (i < 10);
}
