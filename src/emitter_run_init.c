/* emitter_run_init 0x17e490: byte for byte the original's (match_check.py: MATCH, 2026-12-24, once compiled by the
 * game's own compiler, SN Systems' build; no change to the code).
 * Takes an emitter record off the free list and zeroes its 0x20 bytes, as two 128-bit stores of a zero quad in a
 * while (i--) loop (por and sq, as particle_alloc's clear; verified); 0 when none are free. */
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
