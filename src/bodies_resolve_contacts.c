/* bodies_resolve_contacts 0x1a7380: body_resolve_contact for every pair of bodies in the pool where both have
 * +0x14 set (verified). */
#include "collision.h"

void bodies_resolve_contacts(void)
{
    int last = *collision_body_list() - 1;
    Body **p, **q;

    for (p = BODY_POOL_DATA(); p < BODY_POOL_DATA() + last; p++) {
        if (!(*p)->in_contact_list)
            continue;
        for (q = p + 1; q <= BODY_POOL_DATA() + last; q++) {
            if ((*q)->in_contact_list)
                body_resolve_contact(*p, *q);
        }
    }
}
