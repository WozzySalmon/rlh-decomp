/* emitter_free 0x17e4e0: Pushes an emitter record on the free list.
 * Written this way to match: an empty statement between the two stores. */
#include "effect.h"

void emitter_free(EmitterRun *run)
{
    run->next = effect_system.emitter_free;
    DEBUG_STUB();   /* nudge: an empty statement here keeps the original's instruction order */
    effect_system.emitter_free = run;
}
