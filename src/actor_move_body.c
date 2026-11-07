/* actor_move_body 0x1941e0: puts the actor's body (+0xc0) at `to` plus the
 * body's offset from the actor (+0xf0) and flags the actor moved
 * (inferred). */
#include "path.h"

void actor_move_body(Actor *actor, RwV3d *to)
{
    Body *body = ACTOR_BODY(actor);
    RwV3d p;

    p.x = to->x + body->from_actor.x;
    p.y = to->y + body->from_actor.y;
    p.z = to->z + body->from_actor.z;
    actor->flags |= ACTOR_MOVED;
    body->pos = p;
}
