/* hit_side 0x1a3a38: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the offset d is a
 * stack RwV3d (its stores are kept), the two-way test moved after the main block, and each side test written as
 * if/return).
 * Which side of an actor a point is on. d = other_pos - pos; with `arg` set (two-way) it is 0 when d.a > 0, else
 * 1; otherwise by the larger of |d.a| and |d.b|: along a, 0 when d.a > 0 else 1; along b, 2 when d.b < 0 else 3
 * (verified arithmetic; the names of the sides open). */
#include "player.h"

int hit_side(RwV3d *pos, RwV3d *a, RwV3d *b, RwV3d *other_pos, int arg)
{
    RwV3d d;
    float along_a, along_b, abs_a, abs_b;

    d.x = other_pos->x - pos->x;
    d.y = other_pos->y - pos->y;
    d.z = other_pos->z - pos->z;
    along_a = d.x * a->x + d.y * a->y + d.z * a->z;
    if (arg == 0) {
        along_b = d.x * b->x + d.y * b->y + d.z * b->z;
        abs_a = 0.0f <= along_a ? along_a : -along_a;
        abs_b = 0.0f <= along_b ? along_b : -along_b;
        if (abs_b <= abs_a) {
            if (0.0f < along_a)
                return 0;
            return 1;
        }
        if (along_b < 0.0f)
            return 2;
        return 3;
    }
    if (0.0f < along_a)
        return 0;
    return 1;
}
