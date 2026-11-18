/* weapon_orient_to_direction 0x14bf20: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the
 * VU0 unit vector is inline in the body with the buffer's address in a register (an asm taking the pointer and
 * the buffer as a read-write memory operand), the first axis is negated in place, and the three rows are copied
 * through an inline pointer copy).
 * Turns the actor so its forward axis is `direction`: the first
 * axis is the unit (-z, 0, x) of the direction, the second the cross product of that with the
 * direction, matrix_from_axes builds the three rows from them, and they replace the actor's right, up
 * and forward (verified from the disassembly). */
#include "sce_dma_pack.h"
#include "ammo.h"
#include "maths.h"

static inline void v3_copy(RwV3d *d, RwV3d *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

void weapon_orient_to_direction(Actor *actor, RwV3d *direction)
{
    RwV3d cross, side;
    float t[4] __attribute__((aligned(16)));
    RwMatrix m;
    float *p = t;      /* the unit vector runs on VU0 (vrsqrt), inline as in the original (verified) */

    side.x = -direction->z;
    side.y = 0.0f;
    side.z = direction->x;
    p[0] = side.x; p[1] = side.y; p[2] = side.z;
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
        : "=m"(*(SceQword *)t) : "0"(*(SceQword *)t), "r"(p));
    side.x = p[0]; side.y = p[1]; side.z = p[2];
    cross.x = side.y * direction->z - side.z * direction->y;
    cross.y = side.z * direction->x - side.x * direction->z;
    cross.z = side.x * direction->y - side.y * direction->x;
    side.x = -side.x;
    side.y = -side.y;
    side.z = -side.z;
    matrix_from_axes(&m, &side, &cross, direction);
    v3_copy(&actor->right, &m.right);
    v3_copy(&actor->up, &m.up);
    v3_copy(&actor->forward, &m.at);
}
