/* tangent_points_to_circle_xz 0x1b9818: UNCHECKED (match_check.py: NO MATCH, 103 words differ, ours 108 words, original 109; same arithmetic, the VU0 distance and square root; the original keeps the middle point in stack memory and fills the VU0 input arrays partly from registers and partly from stack reloads, ours does not reproduce that load/store pattern). Given a point P (from), a circle's centre Q (centre) and its radius: when P is farther
 * than the radius from Q, writes the two tangent points of the circle seen from P (on the ground plane, x and z; the height interpolated
 * from the line) to out_a and out_b and returns 1, else returns 0 (verified from the disassembly; the port's notes). The distances are
 * taken on VU0 like vu0_distance and vu0_sqrt (inferred). */
#include "ammo.h"
#include "maths.h"

/* maths.h's vu0_distance with the cfc2 result left in a register of the compiler's choosing (the original's is v0; vu0_distance's is t0). */
static __inline__ float vu0_distance_any(RwV3d *a, RwV3d *b)
{
    float va[4] __attribute__((aligned(16)));
    float vb[4] __attribute__((aligned(16)));
    float r;
    int tmp;

    va[0] = a->x; va[1] = a->y; va[2] = a->z;
    vb[0] = b->x; vb[1] = b->y; vb[2] = b->z;
    __asm__ __volatile__(
        "lqc2 $vf4, 0(%2)\n\t"
        "lqc2 $vf5, 0(%3)\n\t"
        "vsub.xyz $vf5, $vf5, $vf4\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 %0, $vi22\n\t"
        "mtc1 %0, %1"
        : "=r"(tmp), "=f"(r) : "r"(va), "r"(vb), "m"(*va), "m"(*vb) : "memory");
    return r;
}

int tangent_points_to_circle_xz(RwV3d *from, RwV3d *centre, RwV3d *out_a, RwV3d *out_b, float radius)
{
    RwV3d mid;
    RwV3d p;
    RwV3d d;
    float half, dist, k, h, t;
    float cz = centre->z, cy = centre->y, cx = centre->x;

    mid.z = (from->z + cz) * 0.5f;
    mid.y = (from->y + cy) * 0.5f;
    mid.x = (from->x + cx) * 0.5f;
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
    out_a->y = p.y + d.y;
    out_a->x = p.x + d.x;
    out_a->z = p.z + d.z;
    out_b->y = p.y - d.y;
    out_b->z = p.z - d.z;
    out_b->x = p.x - d.x;
    {
        RwV3d b;

        b = *out_b;
    }
    return 1;
}
