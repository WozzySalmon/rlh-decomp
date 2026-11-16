/* anim_find_upper_cb 0x19b058: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the
 * skin-found arm comes first, then the plain return).
 * RenderWare atomic callback: stores in *out the first atomic whose geometry (+0x18) has a skin and stops the walk
 * (returns 0); otherwise returns the atomic. */
#include "anim_hierarchy.h"

void *anim_find_upper_cb(void *atomic, void **out)
{
    if (RpSkinGeometryGetSkin(*(void **)((char *)atomic + 0x18))) {
        *out = atomic;
        return 0;
    }
    return atomic;
}
