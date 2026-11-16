/* move_forward_step 0x198748: adds step x the actor's facing axis (the path point's, when attached) to its
 * per-update velocity (+0xf0). */
#include "npc.h"

void move_forward_step(Actor *actor, float step)
{
    RwV3d *axis;
    RwV3d dir;

    if (actor->attach)
        axis = (RwV3d *)((char *)path_point_position(actor->attach) + 0x20);
    else
        axis = &actor->forward;
    dir = *axis;
    actor->velocity.x += step * dir.x;
    actor->velocity.y += step * dir.y;
    actor->velocity.z += step * dir.z;
}
