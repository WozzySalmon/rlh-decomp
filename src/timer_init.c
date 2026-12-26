/* timer_init 0x105068: Init of the timer entity: a tail call of scriptent_init_common (verified: disassembly). */
#include "scriptent.h"

void timer_init(Actor *actor)
{
    scriptent_init_common(actor);
}
