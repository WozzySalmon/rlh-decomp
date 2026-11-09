/* player_orient_to_direction 0x13bd40: UNCHECKED (match_check.py: NO MATCH, 82 words differ, ours 84 words, original 88; the original keeps the direction in registers it reloads from a stack copy and stores the side vector's y from a zeroed stack slot (three `sw zero` the compiler does not fold), and keeps the VU0 normalise's vector at sp+48 by a pointer; ours folds the zero and reads the direction differently). Turns the player so its forward axis is `direction`, as weapon_orient_to_direction does: the side vector is the unit (-z, 0, x) of the direction (normalised on VU0 by vrsqrt, inline), the up vector is its cross product with the direction, matrix_from_axes builds the rows from the negated side, the up and the direction, and they replace the actor's right, up and forward (verified from the disassembly). The third argument is passed by the one caller and never read (verified). */
#include "player.h"

void player_orient_to_direction(Actor *actor, RwV3d *direction, RwV3d *up)
{
    RwV3d cross, d, side;
    RwV3d t __attribute__((aligned(16)));
    RwV3d *tp = &t;
    RwMatrix m;

    cross.x = 0.0f;
    d.x = direction->x;
    d.y = direction->y;
    d.z = direction->z;
    side.x = -d.z;
    side.z = d.x;
    t.x = side.x;
    cross.y = 0.0f;
    cross.z = 0.0f;
    side.y = 0.0f;
    t.y = cross.x;
    t.z = side.z;
    __asm__ __volatile__(   /* unit vector on VU0 (vrsqrt), inline in the original (verified) */
        "lqc2 $vf5, 0(%1)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vrsqrt Q, $vf0w, $vf4x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf5, $vf5, Q\n\t"
        "vnop\n\t"
        "sqc2 $vf5, 0(%1)\n\t"
        : "+m"(t) : "r"(tp));
    side.x = tp->x;
    side.y = tp->y;
    side.z = tp->z;
    cross.x = side.y * d.z - side.z * d.y;
    cross.y = side.z * d.x - side.x * d.z;
    cross.z = side.x * d.y - side.y * d.x;
    side.x = -side.x;
    side.y = -side.y;
    side.z = -side.z;
    matrix_from_axes(&m, &side, &cross, &d);
    actor->right.x = m.right.x; actor->right.y = m.right.y; actor->right.z = m.right.z;
    actor->up.x = m.up.x; actor->up.y = m.up.y; actor->up.z = m.up.z;
    actor->forward.x = m.at.x; actor->forward.y = m.at.y; actor->forward.z = m.at.z;
}
