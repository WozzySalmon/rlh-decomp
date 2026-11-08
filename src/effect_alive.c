/* effect_alive 0x17db18: 0 when the handle names a live effect (index within the table, generation matches and is not 0), else 2 (verified). */
#include "effect.h"

int effect_alive(int handle)
{
    unsigned int index = handle & 0xffff;
    unsigned int generation = (unsigned int)handle >> 16;

    if ((int)index > (int)effect_system.instance_count)
        return 2;
    if (effect_system.instances[index].generation != generation)
        return 2;
    if (generation == 0)
        return 2;
    return 0;
}
