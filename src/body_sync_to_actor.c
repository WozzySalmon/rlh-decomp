/* body_sync_to_actor 0x1a9468: puts a body at its frame's position plus its offset (+0xf0) and makes that the
 * start of the update too (verified arithmetic). */
#include "collision.h"
#include "gameplay.h"

void body_sync_to_actor(Actor *actor)
{
    Body *body = ACTOR_BODY(actor);
    RwV3d p;

    if (!body)
        return;
    p.x = body->frame->pos.x + body->from_actor.x;
    p.y = body->frame->pos.y + body->from_actor.y;
    p.z = body->frame->pos.z + body->from_actor.z;
    body->pos = p;
    body->start = body->pos;
}
