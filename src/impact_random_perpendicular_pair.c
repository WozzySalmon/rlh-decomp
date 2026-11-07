/* impact_random_perpendicular_pair 0x1c2db8: two unit vectors a and b perpendicular to `axis` and to each other: a = axis x (a random vector), b = axis x a; both normalised on VU0. */
#include "fx.h"
#include "system.h"

static void normalize_in_place(RwV3d *v)
{
    float t[4] __attribute__((aligned(16)));

    t[0] = v->x; t[1] = v->y; t[2] = v->z;
    __asm__ __volatile__(
        "lqc2 $vf5, %0\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vrsqrt Q, $vf0w, $vf4x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf5, $vf5, Q\n\t"
        "vnop\n\t"
        "sqc2 $vf5, %0\n\t"
        : "+m"(t));
    v->x = t[0]; v->y = t[1]; v->z = t[2];
}

void impact_random_perpendicular_pair(RwV3d *axis, RwV3d *a, RwV3d *b)
{
    float rx, ry, rz, len2;

    do {
        rx = (float)rand();
        ry = (float)rand();
        rz = (float)rand();
        len2 = (rx * rx + ry * ry) + rz * rz;
        a->x = axis->y * rz - axis->z * ry;
        a->y = axis->z * rx - axis->x * rz;
        a->z = axis->x * ry - axis->y * rx;
    } while ((double)len2 < 1e-6);
    b->x = axis->y * a->z - axis->z * a->y;
    b->y = axis->z * a->x - axis->x * a->z;
    b->z = axis->x * a->y - axis->y * a->x;
    normalize_in_place(b);
    normalize_in_place(a);
}
