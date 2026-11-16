/* anim_clip_length 0x19deb8: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * The length of an animation's current clip (its interpolator's animation duration), or 0 when it has none. */
#include "anim_hierarchy_types.h"

float anim_clip_length(AnimState *anim)
{
    Hierarchy *hierarchy = anim->interp;

    if (hierarchy && hierarchy->anim)
        return hierarchy->anim->duration;
    return 0.0f;
}
