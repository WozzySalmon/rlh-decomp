/* actor_disable_gravity 0x18d0e8: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Clears the body's callback word at +0x1c (the one body_ground_probe sits in; verified), so the body no longer
 * settles on the ground. */
#include "body.h"

void actor_disable_gravity(Actor *actor)
{
    Body *body = (Body *)actor->body;

    if (body)
        body->sweep_flag = 0;
}
