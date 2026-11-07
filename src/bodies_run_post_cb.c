/* bodies_run_post_cb 0x1a7668: calls each body's post-update callback (+0x10) when it has one (verified). */
#include "collision.h"

void bodies_run_post_cb(void)
{
    Body **p;

    for (p = BODY_POOL_DATA(); p <= BODY_POOL_DATA() + (BODY_POOL_COUNT() - 1); p++) {
        Body *body = *p;

        if (body->post_cb)
            body->post_cb(body);
    }
}
