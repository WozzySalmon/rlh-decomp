/* collision_sheet_walls 0x1a60d8: places the body from its frame, then adds one wall segment from pos - half_size
 * to pos + half_size (x and z), kind +0x154, between pos.y and pos.y + step (verified). */
#include "collision.h"

void collision_sheet_walls(Body *b)
{
    RwV3d e, a, c;

    body_place_from_matrix(b);
    e = b->half_size;
    a.x = b->pos.x + e.x;
    a.y = e.y + 0.0f;
    a.z = b->pos.z + e.z;
    c.x = b->pos.x - e.x;
    c.y = 0.0f - e.y;
    c.z = b->pos.z - e.z;
    collision_add_wall_segment(&a, &c, b->wall_kind, b->pos.y, b->pos.y + b->step);
}
