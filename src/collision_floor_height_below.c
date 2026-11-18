/* collision_floor_height_below 0x1a7b98: byte for byte the original's (match_check.py: MATCH, 2026-11-16, the nine
 * vector stores written in the order the original's scheduler emits them).
 * Casts a line straight down `distance` from p through the base world;
 * returns the height it meets, p's own height on a miss, and stores whether it hit in *hit when given (verified).
 * The statements are in the order the original emits its stores (GCC's scheduler keeps this order); the values
 * are all read from p, so the order changes nothing the function does.
 */
#include "collision.h"

float collision_floor_height_below(RwV3d *p, int *hit, float distance)
{
    RwV3d bottom;
    RwV3d from;
    RwV3d to;
    float t;
    int found;

    bottom.x = p->x;
    bottom.z = p->z;
    bottom.y = p->y - distance;
    from.x = p->x;
    from.y = p->y;
    to.x = p->x;
    from.z = p->z;
    to.y = p->y - distance;
    to.z = p->z;
    found = collision_line_nearest(world_sections[WORLD_BASE].world, &from, &to, &t);
    if (hit)
        *hit = found;
    if (!found)
        return p->y;
    return p->y + t * (bottom.y - p->y);
}
