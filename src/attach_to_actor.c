/* attach_to_actor 0x192c68: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Attaches `item` to `parent` by the parent's matrix (mode 4, joint 0) and records it as the parent's attached
 * actor (verified). */
#include "attach.h"
#include "item.h"

void attach_to_actor(Actor *item, Actor *parent)
{
    attach_create(parent, item, 4, 0);
    ACTOR_ATTACHED_CHILD(parent) = item;
}
