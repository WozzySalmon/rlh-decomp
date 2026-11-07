/* body_disable_collision 0x1a9410: clears the post-update callback of the actor's body, if it has one (verified). */
#include "body.h"

void body_disable_collision(Actor *actor)
{
    Body *body = actor->body;

    if (body)
        body->post_cb = 0;
}
