/* actors_free_deleted 0x18bf90: clears owner links to deleted actors (flag 1), then walks the list backwards: a
 * deleted actor not flagged 0x800 is marked (flags2 0x20) the first time and freed the next (verified). */
#include "actor.h"
#include "pool.h"
#include "save.h"

void actors_free_deleted(void)
{
    Actor **p;

    p = (Actor **)POOL_ITEMS(&actor_pool);
    while (p < (Actor **)POOL_ITEMS(&actor_pool) + *actor_list_count) {
        Actor *a = *p;
        if (a->owner && (a->owner->flags & 1))
            a->owner = 0;
        p++;
    }
    p = (Actor **)POOL_ITEMS(&actor_pool) + *actor_list_count;
    while ((Actor **)POOL_ITEMS(&actor_pool) < p) {
        Actor *a = p[-1];
        p--;
        if (a->flags & 1) {
            if (a->flags & 0x800)
                continue;
            if (a->flags2 & 0x20)
                actor_free(a);
            else
                a->flags2 |= 0x20;
        }
    }
}
