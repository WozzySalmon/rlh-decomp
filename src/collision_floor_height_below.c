/* collision_floor_height_below 0x1a7b98: casts a line straight down `distance` from p through the base world;
 * returns the height it meets, p's own height on a miss, and stores whether it hit in *hit when given (verified).
 */
#include "collision.h"

float collision_floor_height_below(RwV3d *p, int *hit, float distance)
{
    RwV3d from, to;
    float t;
    int found;

    from.x = p->x; from.y = p->y; from.z = p->z;
    to.x = p->x; to.y = p->y - distance; to.z = p->z;
    found = collision_line_nearest(world_sections[WORLD_BASE].world, &from, &to, &t);
    if (hit)
        *hit = found;
    if (!found)
        return p->y;
    return p->y + t * (to.y - p->y);
}
