/* effect_instance_free 0x17f100: Marks an effect record free (generation 0) and pushes it on the free list. */
#include "effect.h"

void effect_instance_free(EffectInstance *instance)
{
    EffectInstance *head;

    instance->generation = 0;
    head = effect_system.instance_free;
    instance->next = head;
    do {   /* nudge: a block of its own keeps the original's store order */
        effect_system.instance_free = instance;
    } while (0);
}
