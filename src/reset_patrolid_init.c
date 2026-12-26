/* reset_patrolid_init 0x102af8: Init of the reset-patrol-id entity: a tail call of scriptent_init_common, which arms
 * it (verified: disassembly). */
#include "scriptent.h"

void reset_patrolid_init(Actor *actor)
{
    scriptent_init_common(actor);
}
