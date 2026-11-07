/* anim_pool_alloc 0x19a800: the first record of the animation pool whose +0x70 word is 0 (free), or 0 when none is. */
#include "anim.h"

AnimState *anim_pool_alloc(void)
{
    int i;

    for (i = 0; i < anim_pool_count; i++)
        if (anim_pool[i].has_model_flag == 0)
            return &anim_pool[i];
    return 0;
}
