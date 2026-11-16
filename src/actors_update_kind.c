/* actors_update_kind 0x18e2a0: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Ticks every actor of one kind that is not attached to another, deleted or hidden (flags 1, or both 4 and 8);
 * clears flag 0x4000000 on each. */
#include "actor_update.h"

void actors_update_kind(int kind)
{
    Actor *actor;

    for (actor = kind_lists[kind].first; actor; actor = actor->next_of_kind) {
        unsigned int flags = actor->flags;

        actor->flags = flags & ~0x4000000;
        if (actor->attach)
            continue;
        if (flags & 1)
            continue;
        if ((flags & 0xc) == 0xc)
            continue;
        actor_tick(actor);
    }
}
