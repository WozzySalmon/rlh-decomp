/* tangent_points_to_circle_xz 0x1b9818: UNCHECKED (match_check.py: NO MATCH, 3 words differ, ours 109 words,
 * original 109; the original's VU0 vectors sit at sp+48 and sp+64; ours at sp+64 and sp+80 (two addiu
 * constants and one sp-relative store)).
 * The VU0 input is two adjacent u_long128 locals filled through one float pointer; the pointer lands in v0
 * without a pin when $2 is left out of the asm clobbers. The original puts the two vectors at sp+48 and
 * sp+64 and lets the second-point local overlap the first; ours puts them at sp+64 and sp+80, so only the
 * two pointer constants and the first vector's sp-relative store differ (verified from --show).
 * Given a point P (from), a circle's centre Q (centre) and its radius: when P is farther
 * than the radius from Q, writes the two tangent points of the circle seen from P (on the ground plane, x and z; the height interpolated
 * from the line) to out_a and out_b and returns 1, else returns 0 (verified from the disassembly; the port's notes). The distances are
 * taken on VU0 like vu0_distance and vu0_sqrt (inferred). */
#include "ammo.h"
#include "maths.h"

/* maths.h's vu0_distance with the cfc2 result left in a register of the compiler's choosing (the original's is v0; vu0_distance's is t0). */
static __inline__ float vu0_distance_any(RwV3d *a, RwV3d *b)
{
    u_long128 va, vb;
    float *pa;
    float r;

    pa = (float *)&va;   /* vb is the next block: pa[4..6] are its three floats */
    pa[0] = a->x; pa[1] = a->y; pa[2] = a->z;
    pa[4] = b->x; pa[5] = b->y; pa[6] = b->z;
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
        : "=f"(r) : "r"(pa), "r"(pa + 4) : "memory");
    return r;
}

int tangent_points_to_circle_xz(RwV3d *from, RwV3d *centre, RwV3d *out_a, RwV3d *out_b, float radius)
{
    RwV3d mid;
    RwV3d p;
    RwV3d d;
    float half, dist, k, h, t;
    float cz = centre->z, cy = centre->y, cx = centre->x;

    mid.x = (from->x + cx) * 0.5f;
    mid.y = (from->y + cy) * 0.5f;
    mid.z = (from->z + cz) * 0.5f;
    p.x = mid.x; p.y = mid.y; p.z = mid.z;
    d.x = cx; d.y = cy; d.z = cz;
    half = vu0_distance_any(&p, &d);
    dist = half + half;
    if (dist <= radius)
        return 0;
    k = (dist * half - radius * radius) / dist;
    h = vu0_sqrt(half * half - k * k);
    t = k / half;
    p.x = mid.x + t * (cx - mid.x);
    p.y = mid.y + t * (cy - mid.y);
    p.z = mid.z + t * (cz - mid.z);
    d.x = h / half * (cz - mid.z);
    d.y = 0;
    d.z = -h / half * (cx - mid.x);
    {
        RwV3d b;   /* the original keeps a copy of the second point in a local (the slot the VU0 input held),
                    * and stores out_b from it; nothing reads the copy afterwards (verified stores; purpose open) */

        out_a->y = p.y + d.y;
        out_a->x = p.x + d.x;
        out_a->z = p.z + d.z;
        b.x = p.x - d.x;
        b.y = p.y - d.y;
        b.z = p.z - d.z;
        out_b->y = b.y;
        out_b->z = b.z;
        out_b->x = b.x;
    }
    return 1;
}
