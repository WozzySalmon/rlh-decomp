/* attach_pool_alloc 0x18af98: the first free slot of the attachment pool (free while Attach.in_use is zero), or 0 when all are taken. */
#include "actor_create.h"

Attach *attach_pool_alloc(void)
{
    int i;

    for (i = 0; i < attach_pool_count; i++) {
        if (attach_pool[i].attach.in_use == 0)
            return &attach_pool[i].attach;
    }
    return 0;
}
