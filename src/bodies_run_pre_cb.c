/* bodies_run_pre_cb 0x1a7538: calls each body's pre-update callback (+0x0c) when it has one (verified). */
#include "collision.h"

void bodies_run_pre_cb(void)
{
    Body **p;

    for (p = BODY_POOL_DATA(); p <= BODY_POOL_DATA() + (BODY_POOL_COUNT() - 1); p++) {
        Body *body = *p;

        if (body->pre_cb)
            body->pre_cb(body);
    }
}
