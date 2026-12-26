/* actor_move_init 0x102278: Init of the actor-move entity: a tail call of scriptent_init_common, which arms it
 * (verified: disassembly). */
#include "scriptent.h"

void actor_move_init(Actor *actor)
{
    scriptent_init_common(actor);
}
