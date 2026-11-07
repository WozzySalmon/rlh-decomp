/* actor_distance 0x1921e0: the distance between two actors' positions
 * (an attached actor's through its parent), squared on the FPU and rooted
 * on VU0 (verified). */
#include "attach.h"

float actor_distance(Actor *a, Actor *b)
{
    RwV3d *pa = a->attach ? actor_target_position(a->attach) : &a->pos;
    RwV3d *pb = b->attach ? actor_target_position(b->attach) : &b->pos;
    RwV3d d;

    d.x = pa->x - pb->x;
    d.y = pa->y - pb->y;
    d.z = pa->z - pb->z;
    return vu0_sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
}
