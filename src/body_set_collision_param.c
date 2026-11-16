/* body_set_collision_param 0x1a93f8: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Sets the actor's body flag at +0x14 (the one bodies_resolve_contacts pairs on), when it has a body (verified).
 */
#include "collision.h"
#include "gameplay.h"

void body_set_collision_param(Actor *actor, int value)
{
    Body *body = ACTOR_BODY(actor);

    if (body)
        body->in_contact_list = value;
}
