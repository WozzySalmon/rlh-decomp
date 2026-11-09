/* scriptent_free_children 0x102c38: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * For a type-0x1f actor, walks the spawn list (actor_spawn_list, linked at +0x34) and frees every actor whose owner
 * field (+0x18c) is this actor, counting the list's length down (verified: disassembly; the role is inferred). */
#include "scriptent.h"

OWN(0x40f540, int spawn_list_length);   /* scriptent.h names it */

void scriptent_free_children(Actor *actor)
{
    ActorListNode *node;

    if (actor->type == 0x1f) {
        for (node = actor_spawn_list; node; node = node->next) {
            if (ACTOR_SPAWN_OWNER(node) == actor) {
                actor_free((Actor *)node);
                spawn_list_length--;
            }
        }
    }
}
