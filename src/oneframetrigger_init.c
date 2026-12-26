/* oneframetrigger_init 0x102a40: Init of a one-frame trigger: sets its state (actor +0x270) to 0, idle (verified:
 * disassembly). */
#include "scriptent.h"

void oneframetrigger_init(Actor *actor)
{
    ACTOR_STATE(actor) = 0;
}
