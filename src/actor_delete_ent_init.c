/* actor_delete_ent_init 0x100540: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Init of the actor-delete entity: the common script entity init, which
 * arms it (verified: a tail call). */
#include "scriptent.h"

void actor_delete_ent_init(Actor *actor)
{
    scriptent_init_common(actor);
}
