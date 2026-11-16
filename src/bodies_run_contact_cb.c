/* bodies_run_contact_cb 0x1a7470: calls each body's contact callback (+0x1c) when it has one, its actor moved this
 * update (flags & 0x2000000) and the actor's flags2 bit 8 is clear (verified). */
#include "collision.h"

void bodies_run_contact_cb(void)
{
    Body **p;

    for (p = BODY_POOL_DATA(); p <= BODY_POOL_DATA() + (BODY_POOL_COUNT() - 1); p++) {
        Body *body = *p;
        void (*cb)(Body *) = BODY_CONTACT_CB(body);

        if (cb && (body->actor->flags & ACTOR_MOVED) && !(body->actor->flags2 & 8))
            cb(body);
    }
}
