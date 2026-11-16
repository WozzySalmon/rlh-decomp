/* body_enable_collision 0x1a9428: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Gives a body with no post callback the wall collision (body_collide_walls) and runs its +0x08 callback on it
 * (verified). */
#include "collision.h"
#include "gameplay.h"

void body_enable_collision(Actor *actor)
{
    Body *body = ACTOR_BODY(actor);

    if (body && !body->post_cb) {
        body->post_cb = body_collide_walls;
        body->init_cb(body);
    }
}
