/* actor_slide_step 0x198800: adds a step along the actor's negated right axis (the path point's first row, when
 * attached) to its per-update velocity (+0xf0). */
#include "npc.h"

void actor_slide_step(Actor *actor, float step)
{
    RwV3d *axis;
    RwV3d dir;

    if (actor->attach)
        axis = path_point_position(actor->attach);
    else
        axis = &actor->right;
    dir.x = -axis->x;
    dir.y = -axis->y;
    dir.z = -axis->z;
    actor->velocity.x += step * dir.x;
    actor->velocity.y += step * dir.y;
    actor->velocity.z += step * dir.z;
}
