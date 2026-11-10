/* actor_of_kind_type 0x192cc0: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * The first actor of a kind whose type is
 * `type`, else 0. */
#include "actor.h"

Actor *actor_of_kind_type(int kind, int type)
{
    Actor *actor;

    for (actor = kind_lists[kind].first; actor != 0; actor = actor->next_of_kind)
        if (actor->type == type)
            return actor;
    return 0;
}
