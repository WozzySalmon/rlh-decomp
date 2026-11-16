/* body_collides 0x1a94f0: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Whether the actor has a body with a post callback (+0x10) set (verified). */
#include "collision.h"
#include "gameplay.h"

int body_collides(Actor *actor)
{
    Body *body = ACTOR_BODY(actor);

    if (body)
        return body->post_cb != 0;
    return 0;
}
