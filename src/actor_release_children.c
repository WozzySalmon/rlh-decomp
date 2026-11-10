/* actor_release_children 0x192b80: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Releases every actor attached to the
 * given one. */
#include "attach.h"

void actor_release_children(Actor *parent)
{
    Actor *child = parent->first_child;

    while (child != 0) {
        Actor *next = child->next_child;
        attach_release(parent, child);
        child = next;
    }
}
