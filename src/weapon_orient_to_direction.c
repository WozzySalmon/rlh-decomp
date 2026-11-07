/* weapon_orient_to_direction 0x14bf20: turns the actor so its forward axis is `direction`: the first
 * axis is the unit (-z, 0, x) of the direction, the second the cross product of that with the
 * direction, matrix_from_axes builds the three rows from them, and they replace the actor's right, up
 * and forward (verified from the disassembly). */
#include "ammo.h"
#include "maths.h"

/* unit vector on VU0 (vrsqrt), as the original does inline (verified) */
static void unit_vector(RwV3d *v)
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

void weapon_orient_to_direction(Actor *actor, RwV3d *direction)
{
    RwV3d side, minus_side, cross;
    RwMatrix m;
    float dx = direction->x, dy = direction->y, dz = direction->z;

    side.x = -dz;
    side.y = 0.0f;
    side.z = dx;
    unit_vector(&side);
    cross.x = side.y * dz - side.z * dy;
    cross.y = side.z * dx - side.x * dz;
    cross.z = side.x * dy - side.y * dx;
    minus_side.x = -side.x;
    minus_side.y = -side.y;
    minus_side.z = -side.z;
    matrix_from_axes(&m, &minus_side, &cross, direction);
    actor->right.x = m.right.x; actor->right.y = m.right.y; actor->right.z = m.right.z;
    actor->up.x = m.up.x; actor->up.y = m.up.y; actor->up.z = m.up.z;
    actor->forward.x = m.at.x; actor->forward.y = m.at.y; actor->forward.z = m.at.z;
}
