/* actor_move_update 0x102270: the actor mover's update is the common
 * script-entity update (a tail jump). */
#include "scriptent.h"

void actor_move_update(Actor *actor)
{
    scriptent_update_common(actor);
}
