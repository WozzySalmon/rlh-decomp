/* spline_bisect_outside 0x1d80f0: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the probe
 * is a 0x60-byte walker copy filled field by field through a pointer-taking copy helper, the two-point blend is
 * spline_walker_point with its points held as pointers, the difference computes its three values before storing
 * them, and param has a working copy).
 * Up to ten bisections between the walker's parameter and `param` (to where the spline is inside the radius of the
 * target), leaving the walker at the last parameter still outside it; stops when the two are within `tolerance`.
 * (verified) */
#include "spline.h"

/* The walker through `looped`, the part the probe holds: 0x60 bytes (the
 * original's frame puts the first local after the probe at +0x60: verified). */
typedef struct SplineProbe {
    Spline *spline;
    char pad_04[0x0c];           /* +0x04 pads control to 16 bytes, as SplineWalker (inferred) */
    ControlPoint control[4];
    float t;
    int segment;
    int segments;
    int looped;
} SplineProbe;

/* to = from, a field at a time: the original passes both addresses, so the
 * copy reads and writes through base registers (verified). */
static __inline__ void vec_copy(RwV3d *to, RwV3d *from)
{
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
}

/* out = a - b, with all three differences computed before any is stored (the
 * original's schedule has them so: verified). */
static __inline__ void vec_sub(RwV3d *out, RwV3d *a, RwV3d *b)
{
    float tx = a->x - b->x;
    float ty = a->y - b->y;
    float tz = a->z - b->z;

    out->x = tx;
    out->y = ty;
    out->z = tz;
}

/* spline_walker_point's blend for a two-point spline, with the two points it
 * blends held as pointers: the original keeps their addresses in registers
 * across the loop (verified). */
static __inline__ void probe_point(SplineProbe *probe, RwV3d *out)
{
    if (probe->spline->count == 2) {
        float u = 1.0f - probe->t;
        RwV3d a, b;
        RwV3d *p1 = &probe->control[1].pos, *p2 = &probe->control[2].pos;

        a.x = u * p1->x;
        a.y = u * p1->y;
        a.z = u * p1->z;
        b.x = probe->t * p2->x;
        b.y = probe->t * p2->y;
        b.z = probe->t * p2->z;
        out->x = a.x + b.x;
        out->y = a.y + b.y;
        out->z = a.z + b.z;
    } else {
        spline_point(out, &probe->control[0].pos, &probe->control[1].pos,
                     &probe->control[2].pos, &probe->control[3].pos, probe->t);
    }
}

void spline_bisect_outside(SplineWalker *w, float param, float tolerance)
{
    SplineProbe probe;
    RwV3d *p0, *p1, *p2, *p3;
    int i = 0;
    float cur = param;   /* the parameter the bisection moves (a working copy, as the original has it) */

    probe.spline = w->spline;
    p0 = &probe.control[0].pos;
    p1 = &probe.control[1].pos;
    p2 = &probe.control[2].pos;
    p3 = &probe.control[3].pos;
    vec_copy(p0, &w->control[0].pos);
    vec_copy(p1, &w->control[1].pos);
    vec_copy(p2, &w->control[2].pos);
    vec_copy(p3, &w->control[3].pos);
    probe.t = w->t;
    probe.segment = w->segment;
    probe.segments = w->segments;
    probe.looped = w->looped;
    do {
        float mid = spline_param_midpoint(w, cur);
        RwV3d d, p;

        spline_seek((SplineWalker *)&probe, mid);
        probe_point(&probe, &p);
        vec_sub(&d, &w->target, &p);
        if (w->radius2 <= (d.x * d.x + d.y * d.y) + d.z * d.z)
            cur = mid;
        else
            spline_seek(w, mid);
        i++;
        if (spline_param_gap(w, cur) <= tolerance)
            i = 10;
    } while (i < 10);
}
