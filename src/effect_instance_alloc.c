/* effect_instance_alloc 0x17f088: takes an effect record off the free list, zeroes its whole 0x70 bytes as seven
 * 128-bit stores of a zero quad in a while (i--) loop (por and sq, as particle_alloc's clear; verified), stamps it
 * with the next generation (1 to 0x7fff, then back to 1); 0 when none are free. The generation counter is this
 * file's own gp-relative global (OWN; gpref.py: only this function reaches it). Not yet the original's words: 3
 * words differ, the clear's pointer is in t0 where the original has v1 (as in emitter_run_init: our zero quad's
 * store makes reload spill v0 and v1; open). */
#include "effect.h"
#include "sce_dma_pack.h"

OWN(0x410010, int effect_generation);

EffectInstance *effect_instance_alloc(void)
{
    EffectInstance *instance;
    int i;
    SceQword *q;

    instance = effect_system.instance_free;
    if (instance == 0)
        return 0;
    effect_system.instance_free = instance->next;
    q = (SceQword *)instance;
    i = 7;
    while (i--)
        *q++ = 0;
    instance->generation = effect_generation++;
    if (effect_generation > 0x7fff)
        effect_generation = 1;
    return instance;
}
