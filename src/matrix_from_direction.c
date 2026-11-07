/* matrix_from_direction 0x1b7508: a matrix whose rows come from `direction`:
 * n = normalize(-z, 0, x) (VU0 vrsqrt), c = n x direction, then
 * matrix_from_axes(out, -n, c, direction). */
#include "maths.h"

void matrix_from_direction(RwMatrix *out, RwV3d *direction)
{
    float n[4] __attribute__((aligned(16)));
    RwV3d neg, c;
    float dx = direction->x, dy = direction->y, dz = direction->z;

    n[0] = -dz;
    n[1] = 0.0f;
    n[2] = dx;
    n[3] = 0.0f;
    __asm__ __volatile__(
        "lqc2 $vf5, %0\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vrsqrt Q, $vf0w, $vf4x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf5, $vf5, Q\n\t"
        "vnop\n\t"
        "sqc2 $vf5, %0"
        : "+m"(n));
    neg.x = -n[0];
    neg.y = -n[1];
    neg.z = -n[2];
    c.x = n[1] * dz - n[2] * dy;
    c.y = n[2] * dx - n[0] * dz;
    c.z = n[0] * dy - n[1] * dx;
    matrix_from_axes(out, &neg, &c, direction);
}
