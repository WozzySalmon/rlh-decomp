/* anim_find_skin_cb 0x19b970: RenderWare atomic callback: stores in *out the first atomic that has a skin hierarchy and stops the walk (returns 0); otherwise returns the atomic. */
#include "anim_hierarchy.h"

void *anim_find_skin_cb(void *atomic, void **out)
{
    if (!RpSkinAtomicGetHAnimHierarchy(atomic))
        return atomic;
    *out = atomic;
    return 0;
}
