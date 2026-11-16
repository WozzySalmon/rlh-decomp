/* actor_free 0x18bc10: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the serial store is
 * unconditional before the null-checked destroy, which the delay slot then holds).
 * Frees an actor: runs its free hook, unlinks it from its kind list, the actor grid, its parent and its children,
 * clears its serial and destroys it (model, body, pool slot). */
#include "actor_create.h"
#include "grid.h"

void actor_free(Actor *actor)
{
    if (actor->free_hook != 0)
        actor->free_hook(actor);
    actor_list_unlink((ActorList *)&kind_lists[actor->kind], actor);
    actor_grid_remove(&actor_grid, actor);
    if (actor->attach != 0)
        actor_detach_from_parent(actor);
    actor_release_children(actor);
    actor->serial = 0;
    if (actor != 0)
        actor_destroy(actor, 3);
}
