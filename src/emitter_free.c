/* emitter_free 0x17e4e0: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since an empty statement
 * between the two stores (decomp-permuter, 2026-11-13)).
 * Pushes an emitter record on the free list. */
#include "effect.h"

void emitter_free(EmitterRun *run)
{
    run->next = effect_system.emitter_free;
    do { } while (0);   /* nudge: an empty statement here keeps the original's instruction order */
    effect_system.emitter_free = run;
}
