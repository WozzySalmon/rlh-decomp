/* effect_instance_alloc 0x17f088: takes an effect record off the free list, zeroes its whole 0x70 bytes, stamps it
 * with the next generation (1 to 0x7fff, then back to 1); 0 when none are free. */
#include "effect.h"

EffectInstance *effect_instance_alloc(void)
{
    EffectInstance *instance = effect_system.instance_free;
    int i;

    if (instance == 0)
        return 0;
    effect_system.instance_free = instance->next;
    for (i = 0; i < 7; i++)
        __asm__ __volatile__("sq $0, %0" : "=m"(((char (*)[16])instance)[i]));
    instance->generation = effect_generation;
    effect_generation = effect_generation + 1;
    if (effect_generation > 0x7fff)
        effect_generation = 1;
    return instance;
}
