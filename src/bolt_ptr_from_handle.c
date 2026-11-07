/* bolt_ptr_from_handle 0x185d48: the bolt a handle names, or 0 when the slot is out of range or the generation is zero or stale. */
#include "bolt.h"

Bolt *bolt_ptr_from_handle(int handle)
{
    int index = handle & 0xffff;
    unsigned int generation = (unsigned int)handle >> 16;
    Bolt *bolt;

    if (index < 0)
        return 0;
    if (index >= bolt_pool.count)
        return 0;
    if (generation == 0)
        return 0;
    bolt = bolt_pool.records + index;
    if (bolt->generation != generation)
        return 0;
    return bolt;
}
