/* matrix_from_direction 0x1b7508: byte for byte the original's (match_check.py: MATCH, 2026-11-16, since the unit
 * vector runs inline on VU0 through a pointer to its 16-byte-aligned buffer, as in weapon_orient_to_direction, and
 * the side axis is negated in place after the cross product).
 * The matrix facing `direction`: the side axis is the unit (-z, 0, x) of the direction, the second the cross
 * product of that with the direction, and matrix_from_axes turns the two into the three rows (verified from the
 * disassembly). */
#include "sce_dma_pack.h"
#include "maths.h"

void matrix_from_direction(RwMatrix *out, RwV3d *direction)
{
    RwV3d c, neg;
    float v[4] __attribute__((aligned(16)));
    float *p = v;      /* the unit vector runs on VU0 (vrsqrt), inline as in the original (verified) */

    neg.x = -direction->z;
    neg.y = 0.0f;
    neg.z = direction->x;
    p[0] = neg.x; p[1] = neg.y; p[2] = neg.z;
    __asm__ __volatile__(
        "lqc2 $vf5, 0(%2)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vrsqrt Q, $vf0w, $vf4x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf5, $vf5, Q\n\t"
        "vnop\n\t"
        "sqc2 $vf5, 0(%2)\n\t"
        : "=m"(*(SceQword *)v) : "0"(*(SceQword *)v), "r"(p));
    neg.x = p[0]; neg.y = p[1]; neg.z = p[2];
    c.x = neg.y * direction->z - neg.z * direction->y;
    c.y = neg.z * direction->x - neg.x * direction->z;
    c.z = neg.x * direction->y - neg.y * direction->x;
    neg.x = -neg.x;
    neg.y = -neg.y;
    neg.z = -neg.z;
    matrix_from_axes(out, &neg, &c, direction);
}
