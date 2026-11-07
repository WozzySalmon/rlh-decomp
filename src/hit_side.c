/* hit_side 0x1a3a38: which side of an actor a point is on. d = other_pos - pos; with `arg` set (two-way) it is 0 when d.a > 0, else 1; otherwise by the larger of |d.a| and |d.b|: along a, 0 when d.a > 0 else 1; along b, 2 when d.b < 0 else 3 (verified arithmetic; the names of the sides open). */
#include "player.h"

int hit_side(RwV3d *pos, RwV3d *a, RwV3d *b, RwV3d *other_pos, int arg)
{
    float dx = other_pos->x - pos->x;
    float dy = other_pos->y - pos->y;
    float dz = other_pos->z - pos->z;
    float along_a = dx * a->x + dy * a->y + dz * a->z;
    float along_b, abs_a, abs_b;

    if (arg)
        return 0.0f < along_a ? 0 : 1;
    along_b = dx * b->x + dy * b->y + dz * b->z;
    abs_a = 0.0f <= along_a ? along_a : -along_a;
    abs_b = 0.0f <= along_b ? along_b : -along_b;
    if (abs_b <= abs_a)
        return 0.0f < along_a ? 0 : 1;
    if (along_b < 0.0f)
        return 2;
    return 3;
}
