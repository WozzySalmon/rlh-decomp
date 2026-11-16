/* anim_find_skin_cb 0x19b970: byte for byte the original's (match_check.py: MATCH, 2026-11-12, written; the test
 * is on the hierarchy being nonzero with the store and return 0 as the if arm).
 * RenderWare atomic callback: stores in *out the first atomic that has a skin hierarchy and stops the walk
 * (returns 0); otherwise returns the atomic. */
#include "anim_hierarchy.h"

void *anim_find_skin_cb(void *atomic, void **out)
{
    if (RpSkinAtomicGetHAnimHierarchy(atomic)) {
        *out = atomic;
        return 0;
    }
    return atomic;
}
