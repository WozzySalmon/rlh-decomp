/* effect_ptr_from_handle 0x17cbc0: byte for byte the original's (match_check.py: MATCH, 2026-11-20, in plain C:
 * the
 * generation is read at the top and the two generation tests are one ||; it was a forced match before, with an empty
 * asm before the return).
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
    if (generation != instance->generation || generation == 0)
        return 0;
    return instance;
}
