/* segment_radius_crossing 0x1d84f8: where the straight segment control[1] to
 * control[2] crosses the sphere of the walker's radius about its target:
 * of the two crossings (shares along the segment) the one nearer the
 * walker's start value `from`, clamped to 0..1, goes to *share and the
 * result is 1; 0 when the segment is shorter than 0.01 or misses the
 * sphere (verified). */
#include "spline.h"
#include "maths.h"

int segment_radius_crossing(SplineWalker *w, float *share)
{
    RwV3d *a = &w->control[1].pos;
    RwV3d *b = &w->control[2].pos;
    float dx = b->x - a->x, dy = b->y - a->y, dz = b->z - a->z;
    float length2 = dx * dx + dy * dy + dz * dz;
    float ex, ey, ez, c, half_b, disc, root, t_far, t_near;

    if (length2 < 0.0001f)
        return 0;
    ex = a->x - w->target.x;
    ey = a->y - w->target.y;
    ez = a->z - w->target.z;
    c = (ex * ex + ey * ey + ez * ez) - w->radius * w->radius;
    half_b = ex * dx + ey * dy + ez * dz;
    disc = half_b * half_b - length2 * c;
    if (disc < 0.0f)
        return 0;
    root = vu0_sqrt(disc);
    t_far = (-half_b + root) / length2;
    t_near = (-half_b - root) / length2;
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
