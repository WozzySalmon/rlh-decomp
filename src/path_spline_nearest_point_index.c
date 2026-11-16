/* path_spline_nearest_point_index 0x1936b0: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since
 * the VU0 distance's operand block is one aligned float[8] filled through plain pointers pa and pb set inside the
 * loop (so GCC hoists them into registers and does not forward the copies), with no memory clobber on the asm so
 * the position loads and the point count stay hoisted, the output copy is written member by member through
 * s->points read again, and the point record is read through s->points each pass).
 * The index (as a float) of the
 * point of camera spline `spline` nearest `pos`, the first of equals;
 * copies that point to `out` if given (verified). */
#include "path.h"

/* `limit` is the fourth parameter the original's callers pass (camera_setup gives
 * it the camera's distance); no path of it reads the value (verified: every word
 * matches without a use of $f12, match_check.py). */
float path_spline_nearest_point_index(RwV3d *pos, int spline, RwV3d *out, float limit)
{
    Spline *s = &camera_spline_table[spline];
    int best_index = 0, i;
    float best = 999999.875f;
    float d;
    RwV3d arg_a, arg_b;
    float v[8] __attribute__((aligned(16)));
    float *pa;
    float *pb;

    for (i = 0; i < s->count; i++) {
        pa = v;
        pb = pa + 4;
        arg_a.x = ((SplinePoint *)s->points)[i].pos.x; arg_a.y = ((SplinePoint *)s->points)[i].pos.y; arg_a.z = ((SplinePoint *)s->points)[i].pos.z;
        arg_b.x = pos->x; arg_b.y = pos->y; arg_b.z = pos->z;
        v[0] = arg_a.x;
        pa[1] = arg_a.y; pa[2] = arg_a.z;
        pa[4] = arg_b.x; pa[5] = arg_b.y; pa[6] = arg_b.z;
        __asm__ __volatile__(
            "lqc2 $vf4, 0(%1)\n\t"
            "lqc2 $vf5, 0(%2)\n\t"
            "vsub.xyz $vf5, $vf5, $vf4\n\t"
            "vmul.xyz $vf4, $vf5, $vf5\n\t"
            "vaddy.x $vf4, $vf4, $vf4\n\t"
            "vaddz.x $vf4, $vf4, $vf4\n\t"
            "vsqrt Q, $vf4x\n\t"
            "vwaitq\n\t"
            "cfc2 $2, $vi22\n\t"
            "mtc1 $2, %0"
            : "=f"(d) : "r"(pa), "r"(pb) : "$2");
        if (d < best) {
            best = d;
            best_index = i;
        }
    }
    if (out) {
        out->x = ((SplinePoint *)s->points)[best_index].pos.x;
        out->y = ((SplinePoint *)s->points)[best_index].pos.y;
        out->z = ((SplinePoint *)s->points)[best_index].pos.z;
    }
    return (float)best_index;
}
