/* body_offset_position 0x194198: writes the actor's body position (+0xc0)
 * minus the body's offset from the actor (+0xf0) into `out` (inferred). */
#include "path.h"

void body_offset_position(RwV3d *out, Actor *actor)
{
    Body *body = ACTOR_BODY(actor);

    out->x = body->pos.x - body->from_actor.x;
    out->y = body->pos.y - body->from_actor.y;
    out->z = body->pos.z - body->from_actor.z;
}
