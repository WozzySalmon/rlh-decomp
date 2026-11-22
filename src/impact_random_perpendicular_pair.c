/* impact_random_perpendicular_pair 0x1c2db8: byte for byte the original's (match_check.py: MATCH, 2026-11-22).
 * Two unit vectors a and b perpendicular to `axis` and to each other: a = axis x (a random vector), b = axis x a;
 * both normalised on VU0 (verified from the words; same shape as random_cross_axes). */
#include "fx.h"
#include "system.h"

static inline void vu0_normalize_at(float *v)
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

void impact_random_perpendicular_pair(RwV3d *axis, RwV3d *a, RwV3d *b)
{
    RwV3d r;
    float len2;
    float t[4] __attribute__((aligned(16)));
    float *d;

    do {
        r.x = (float)rand();
        r.y = (float)rand();
        r.z = (float)rand();
        a->x = axis->y * r.z - axis->z * r.y;
        a->y = axis->z * r.x - axis->x * r.z;
        a->z = axis->x * r.y - axis->y * r.x;
        len2 = (r.x * r.x + r.y * r.y) + r.z * r.z;
    } while ((double)len2 < 1e-6);
    b->x = axis->y * a->z - axis->z * a->y;
    b->y = axis->z * a->x - axis->x * a->z;
    b->z = axis->x * a->y - axis->y * a->x;
    d = t;
    d[0] = b->x; d[1] = b->y; d[2] = b->z;
    vu0_normalize_at(t);
    b->x = d[0]; b->y = d[1]; b->z = d[2];
    d[0] = a->x; d[1] = a->y; d[2] = a->z;
    vu0_normalize_at(t);
    a->x = d[0]; a->y = d[1]; a->z = d[2];
}
