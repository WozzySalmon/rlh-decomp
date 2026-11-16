/* effect_ptr_from_handle 0x17cbc0: byte for byte the original's (match_check.py: MATCH, 2026-11-15, since the
 * generation is read at the top and an empty asm memory statement before the return stops cc1 turning the last
 * test into movz/movn).
 * The effect record a handle names, or 0 when the index is out of range or the generation is stale or zero. */
#include "effect.h"

EffectInstance *effect_ptr_from_handle(int handle)
{
    unsigned int index = handle & 0xffff;
    unsigned int generation = (unsigned int)handle >> 16;
    EffectInstance *instance;

    if (index >= effect_system.instance_count)
        return 0;
    instance = effect_system.instances + index;
    if (generation != instance->generation)
        return 0;
    if (generation == 0)
        return 0;
    asm volatile("" ::: "memory"); /* nudge: without it GCC turns the last test into movz/movn, the original branches */
    return instance;
}
