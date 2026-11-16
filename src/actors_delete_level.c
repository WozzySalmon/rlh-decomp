/* actors_delete_level 0x18bed8: on a level change deletes every actor with no health left (health <= 0) unless
 * flags 0x1000001 mark it kept (inferred meaning, verified code). */
#include "actor.h"
#include "gameplay.h"
#include "pool.h"
#include "save.h"

void actors_delete_level(void)
{
    Actor **p = (Actor **)POOL_ITEMS(&actor_pool);

    while (p < (Actor **)POOL_ITEMS(&actor_pool) + *actor_list_count) {
        Actor *a = *p;
        if (ACTOR_HEALTH(a) <= 0 && !(a->flags & 0x1000001))
            actor_delete(a);
        p++;
    }
}
