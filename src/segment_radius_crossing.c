/* segment_radius_crossing 0x1d84f8: byte for byte the original's (match_check.py: MATCH, 2026-11-16, since the
 * difference vector and both dot products are the file-local inlines with all three differences computed before
 * any store, and the discriminant is squared and then rooted in the one variable, so the root reuses the
 * discriminant's register as the original's does).
 * Where the straight segment control[1] to
 * control[2] crosses the sphere of the walker's radius about its target:
 * of the two crossings (shares along the segment) the one nearer the
 * walker's start value `from`, clamped to 0..1, goes to *share and the
 * result is 1; 0 when the segment is shorter than 0.01 or misses the
 * sphere (verified). */
#include "spline.h"
#include "maths.h"

/* out = p - q, all three differences computed before any is stored (the
 * original's schedule has them so: verified). */
static __inline__ void v3_sub(RwV3d *out, RwV3d *p, RwV3d *q)
{
    float tx, ty, tz;

    tx = p->x - q->x;
    ty = p->y - q->y;
    tz = p->z - q->z;
    out->x = tx;
    out->y = ty;
    out->z = tz;
}

/* p . q, the first two terms added before the third (the original's order:
 * verified). */
static __inline__ float v3_dot(RwV3d *p, RwV3d *q)
{
    return (p->x * q->x + p->y * q->y) + p->z * q->z;
}

int segment_radius_crossing(SplineWalker *w, float *share)
{
    RwV3d d, e;
    /* `disc` holds the discriminant and then its square root: the original
     * reuses the one value (its root ends up in the discriminant's register:
     * verified), and a separate root gave 3 words off. */
    float length2, c, half_b, disc, t_far, t_near;

    v3_sub(&d, &w->control[2].pos, &w->control[1].pos);
    length2 = v3_dot(&d, &d);
    if (length2 < 0.0001f)
        return 0;
    v3_sub(&e, &w->control[1].pos, &w->target);
    c = v3_dot(&e, &e) - w->radius * w->radius;
    half_b = v3_dot(&e, &d);
    disc = half_b * half_b - length2 * c;
    if (disc < 0.0f)
        return 0;
    disc = vu0_sqrt(disc);
    t_near = (-half_b - disc) / length2;
    t_far = (-half_b + disc) / length2;
    if (fpu_abs(t_near - w->from) <= fpu_abs(t_far - w->from))
        *share = t_near;
    else
        *share = t_far;
    if (*share < 0.0f)
        *share = 0.0f;
    else if (1.0f < *share)
        *share = 1.0f;
    return 1;
}
