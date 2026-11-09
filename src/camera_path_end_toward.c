/* camera_path_end_toward 0x110a60: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * For the camera spline `spline`, takes the spline point at index (int)start
 * (a 0x20-byte point, position first), the vector from it to `point`, made a
 * unit vector on VU0 in a 16-aligned stack slot, and its dot product with
 * `forward`: when that is negative it returns 0.0, otherwise the index of the
 * spline's last point (count - 1) as a float (verified). The unit vector is
 * also stored back over the difference (a dead store, verified: the original
 * does it). */
#include "camera_track.h"
#include "camera_actor.h"
#include "path.h"

/* camera_vu0_normalize's instructions on a vector reached through a register,
 * as here the original does (verified) */
static __inline__ void vu0_normalize_at(float *v)
{
    __asm__ __volatile__(
        "lqc2 $vf5, 0(%0)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vrsqrt Q, $vf0w, $vf4x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf5, $vf5, Q\n\t"
        "vnop\n\t"
        "sqc2 $vf5, 0(%0)\n\t"
        : : "r"(v) : "memory");
}

float camera_path_end_toward(RwV3d *point, RwV3d *forward, int spline, float start)
{
    int index = (int)start;
    Spline *s = &camera_spline_table[spline];
    /* The byte sum, offset first: the original's `plus` takes the scaled index
     * as its first operand, which is what puts the index in v0 and the table
     * and points in v1 (verified: the words). */
    SplinePoint *p = (SplinePoint *)(index * 0x20 + (unsigned int)s->points);
    RwV3d diff;
    struct { long align8[0]; float v[4]; } dir __attribute__((aligned(16)));
    float *d = dir.v;
    float dot, dx, dy, dz;

    dx = point->x - p->pos.x;
    dy = point->y - p->pos.y;
    dz = point->z - p->pos.z;
    diff.x = dx; diff.y = dy; diff.z = dz;
    d[0] = diff.x; d[1] = diff.y; d[2] = diff.z;
    vu0_normalize_at(d);
    diff.x = d[0]; diff.y = d[1]; diff.z = d[2];
    dot = diff.x * forward->x + diff.y * forward->y + diff.z * forward->z;
    if (dot < 0.0f)
        return 0.0f;
    return (float)(s->count - 1);
}
