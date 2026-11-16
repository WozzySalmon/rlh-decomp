/* scriptent_free_farthest 0x102fe0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Frees up to the first four actors of the far-actor list (the farthest): each one's spawned children first, then
 * for a kind-7 actor the actor its word +0x1dc points at (inferred: an attached extra actor), then the actor itself;
 * the live-creature counter (creature.h's creature_spawned_count, 0x40f53c) falls for each (verified: disassembly). */
#include "scriptent.h"
#include "actor_kind.h"

OWN(0x40f53c, int creature_spawned_count);   /* creature.h names it */

void scriptent_free_farthest(void *scratch)
{
    int count = far_list_count;
    int i;

    if (count > 4)
        count = 4;
    for (i = 0; i < count; i++) {
        scriptent_free_children(far_list[i].actor);
        if (far_list[i].actor->kind == KIND_CREATURE && ACTOR_FIELD(far_list[i].actor, Actor *, 0x1dc))
            actor_free(ACTOR_FIELD(far_list[i].actor, Actor *, 0x1dc));
        actor_free(far_list[i].actor);
        creature_spawned_count--;
    }
}
