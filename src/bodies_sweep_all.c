/* bodies_sweep_all 0x1a75d0: runs body_sweep_world on every body whose +0x18 is set (verified). */
#include "collision.h"

void bodies_sweep_all(void)
{
    Body **p;

    for (p = BODY_POOL_DATA(); p <= BODY_POOL_DATA() + (BODY_POOL_COUNT() - 1); p++) {
        Body *body = *p;

        if (body->sweep_enabled)
            body_sweep_world(body);
    }
}
