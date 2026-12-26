/* anim_find_upper_cb 0x19b058: RenderWare atomic callback: stores in *out the first atomic whose geometry (+0x18) has
 * a skin and stops the walk (returns 0); otherwise returns the atomic.
 * Written this way to match: the skin-found arm comes first, then the plain return. */
#include "anim_hierarchy.h"

void *anim_find_upper_cb(void *atomic, void **out)
{
    if (RpSkinGeometryGetSkin(((RpAtomic *)atomic)->geometry)) {
        *out = atomic;
        return 0;
    }
    return atomic;
}
