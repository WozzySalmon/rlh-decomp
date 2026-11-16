/* anim_rebind_if_pending 0x19bc68: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Resets the hierarchy; if the crossfade bit (mode 0x10) is set, clears it and binds the clip again. */
#include "anim_hierarchy.h"

void anim_rebind_if_pending(AnimState *anim)
{
    anim_hierarchy_reset(anim);
    if (anim->mode & ANIM_CROSSFADE) {
        anim->mode &= ~ANIM_CROSSFADE;
        anim_clip_bind(anim);
    }
}
