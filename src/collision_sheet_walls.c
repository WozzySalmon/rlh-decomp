/* collision_sheet_walls 0x1a60d8: byte for byte the original's (match_check.py: MATCH, 2026-11-16, since its two
 * copies are member-wise through a pointer, which is what gives the original's lwc1 320(s0) with 4(v0)/8(v0) for
 * the other two, and the pos copy's dead y store that the zero then overwrites).
 * Places the body from its frame, then adds one wall segment from pos - half_size
 * to pos + half_size (x and z), kind +0x154, between pos.y and pos.y + step (verified). */
#include "collision.h"

void collision_sheet_walls(Body *b)
{
    RwV3d e, p, a, c;

    body_place_from_matrix(b);
    copy_vec3(&e, &b->half_size);
    copy_vec3(&p, &b->pos);
    p.y = 0.0f;
    a.x = p.x + e.x;
    a.y = p.y + e.y;
    a.z = p.z + e.z;
    c.x = p.x - e.x;
    c.y = p.y - e.y;
    c.z = p.z - e.z;
    collision_add_wall_segment(&a, &c, b->wall_kind, b->pos.y, b->pos.y + b->step);
}
