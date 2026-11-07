/* actor_copy_position 0x1adb20: copies an actor's position into `out`: its
 * attachment's target position when it has an attachment, else its own. */
#include "actor.h"
#include "attach.h"

void actor_copy_position(Actor *actor, RwV3d *out)
{
    RwV3d *p;

    if (!actor || !out)
        return;
    p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    out->x = p->x;
    out->z = p->z;
    out->y = p->y;
}
