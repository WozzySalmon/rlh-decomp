/* body_update_bounds 0x1a7700: the body's offset (+0xf0) is its local offset (+0xa0) turned by its frame's axes;
 * its position (+0xc0) is the actor's position (the attachment's when attached) plus that (verified arithmetic).
 */
#include "collision.h"

void body_update_bounds(Body *b)
{
    RwMatrix *m = b->frame;
    Actor *actor = b->actor;
    RwV3d *base;
    RwV3d p;

    b->from_actor.x = b->local_offset.x * m->right.x + b->local_offset.y * m->up.x + b->local_offset.z * m->at.x;
    b->from_actor.y = b->local_offset.x * m->right.y + b->local_offset.y * m->up.y + b->local_offset.z * m->at.y;
    b->from_actor.z = b->local_offset.x * m->right.z + b->local_offset.y * m->up.z + b->local_offset.z * m->at.z;
    if (actor->attach)
        base = actor_target_position(actor->attach);
    else
        base = &actor->pos;
    p.x = base->x + b->from_actor.x;
    p.y = base->y + b->from_actor.y;
    p.z = base->z + b->from_actor.z;
    b->pos = p;
}
