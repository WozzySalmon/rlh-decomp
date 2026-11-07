/* emitter_free 0x17e4e0: pushes an emitter record on the free list. */
#include "effect.h"

void emitter_free(EmitterRun *run)
{
    run->next = effect_system.emitter_free;
    effect_system.emitter_free = run;
}
