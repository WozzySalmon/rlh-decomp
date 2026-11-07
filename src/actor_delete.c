/* actor_delete 0x18bdc8: marks an actor deleted (flag 1) the first time and runs its destroy hook; first takes one off the counter of the kind-1 actor at +0x178. */
#include "actor_create.h"

void actor_delete(Actor *actor)
{
    Actor *other = ACTOR_FIELD(actor, Actor *, 0x178);   /* an actor it counts in (inferred; role open) */

    if (other != 0 && other->kind == 1)
        ACTOR_FIELD(other, int, 0x1f8) = ACTOR_FIELD(other, int, 0x1f8) - 1;
    if (!(actor->flags & 1)) {
        actor->flags = actor->flags | 1;
        if (actor->destroy != 0)
            actor->destroy(actor);
    }
}
