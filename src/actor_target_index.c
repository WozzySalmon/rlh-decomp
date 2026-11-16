/* actor_target_index 0x18c428: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * The world section (+0x16c) of the actor it is attached to, else of its owner, else of itself; -1 for no actor
 * (verified). */
#include "attach.h"

int actor_target_index(Actor *actor)
{
    Attach *attach;

    if (!actor)
        return -1;
    attach = actor->attach;
    if (attach && attach->parent)
        actor = attach->parent;
    else if (actor->owner)
        actor = actor->owner;
    return ACTOR_WORLD_SECTION(actor);
}
