/* actor_enable_gravity 0x18d100: puts body_ground_probe (0x1a6a58) back in the body's callback word at +0x1c (verified). */
#include "body.h"

void body_ground_probe(Body *body);   /* 0x1a6a58 */

void actor_enable_gravity(Actor *actor)
{
    Body *body = (Body *)actor->body;

    if (body)
        BODY_CONTACT_CB(body) = body_ground_probe;
}
