/* random_perpendicular_basis 0x1d5650: the same routine as random_cross_axes 0x1de968, a second copy in the explosion code: two unit vectors a and b perpendicular to `dir` and to each other: a = dir x (a random vector), b = dir x a, redrawn while the random vector's squared length is under 1e-6; both normalised on VU0 (verified). */
#include "maths.h"
#include "system.h"
#include "explosion.h"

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

void random_perpendicular_basis(RwV3d *dir, RwV3d *a, RwV3d *b)
{
    float rx, ry, rz, len2;

    do {
        rx = (float)rand();
        ry = (float)rand();
        rz = (float)rand();
        len2 = (rx * rx + ry * ry) + rz * rz;
        a->x = dir->y * rz - dir->z * ry;
        a->y = dir->z * rx - dir->x * rz;
        a->z = dir->x * ry - dir->y * rx;
    } while ((double)len2 < 1e-6);
    b->x = dir->y * a->z - dir->z * a->y;
    b->y = dir->z * a->x - dir->x * a->z;
    b->z = dir->x * a->y - dir->y * a->x;
    normalize_in_place(b);
    normalize_in_place(a);
}
