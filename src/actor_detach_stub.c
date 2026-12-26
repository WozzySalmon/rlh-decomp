/* actor_detach_stub 0x192cb0: A tail jump to actor_detach_from_parent with the same argument (verified from the
 * disassembly). */
#include "actor_create.h"

void actor_detach_stub(Actor *actor)
{
    actor_detach_from_parent(actor);
}
