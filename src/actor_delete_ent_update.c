/* actor_delete_ent_update 0x100538: Update of the actor-delete entity: the common script entity update (verified: a
 * tail call). */
#include "scriptent.h"

void actor_delete_ent_update(Actor *actor)
{
    scriptent_update_common(actor);
}
