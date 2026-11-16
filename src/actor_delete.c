/* actor_delete 0x18bdc8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the busy
 * count is a member of the spawner's data block at +0x168: the block base in a register, then 144(base)).
 * Marks an actor deleted (flag 1) the first time and runs its destroy hook; first takes one off the
 * busy count (inferred) of the kind-1 spawner at +0x178. */
#include "actor_create.h"
#include "actor_kind.h"
#include "spawner.h"

void actor_delete(Actor *actor)
{
    Actor *spawner = SPAWNED_BY(actor);   /* the spawn that made it (inferred) */

    if (spawner != 0 && spawner->kind == KIND_ACTOR_SPAWN) {
        ActorSpawnData *d = ACTOR_SPAWN_DATA(spawner);
        d->busy = d->busy - 1;
    }
    if (!(actor->flags & 1)) {
        actor->flags = actor->flags | 1;
        if (actor->destroy != 0)
            actor->destroy(actor);
    }
}
