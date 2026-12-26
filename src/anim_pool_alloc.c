/* anim_pool_alloc 0x19a800: The first record of the animation pool whose +0x70 word is 0 (free), or 0 when none is.
 * Written this way to match: the count is this file's own gp-relative data, and the loop breaks out and re-tests i <
 * count, which gives the original's peeled first record and pointer walk. */
#include "anim.h"

OWN(0x4101a4, int anim_pool_count);   /* anim.h names it */

AnimState *anim_pool_alloc(void)
{
    int i;

    for (i = 0; i < anim_pool_count; i++)
        if (anim_pool[i].has_model_flag == 0)
            break;
    if (i < anim_pool_count)
        return &anim_pool[i];
    return 0;
}
