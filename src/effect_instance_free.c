/* effect_instance_free 0x17f100: marks an effect record free (generation 0) and pushes it on the free list. */
#include "effect.h"

void effect_instance_free(EffectInstance *instance)
{
    instance->generation = 0;
    instance->next = effect_system.instance_free;
    effect_system.instance_free = instance;
}
