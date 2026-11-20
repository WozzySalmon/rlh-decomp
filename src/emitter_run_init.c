/* emitter_run_init 0x17e490: takes an emitter record off the free list and zeroes its 0x20 bytes, as two 128-bit
 * stores of a zero quad in a while (i--) loop (por and sq, as particle_alloc's clear; verified); 0 when none are
 * free. Not yet the original's words: 3 words differ, the clear's pointer is in t0 where the original has v1 (our
 * zero quad's store makes reload spill v0 and v1; open). */
#include "effect.h"
#include "sce_dma_pack.h"

EmitterRun *emitter_run_init(void)
{
    EmitterRun *run;
    int i;
    SceQword *q;

    run = effect_system.emitter_free;
    if (run != 0) {
        effect_system.emitter_free = run->next;
        q = (SceQword *)run;
        i = 2;
        while (i--)
            *q++ = 0;
    }
    return run;
}
