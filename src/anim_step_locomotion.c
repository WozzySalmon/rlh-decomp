/* anim_step_locomotion 0x19bc28: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * The locomotion rates, then the crossfade blend; returns the rates' result. */
#include "anim_hierarchy.h"
#include "anim.h"


int anim_step_locomotion(AnimState *anim)
{
    int frames = anim_locomotion_rates(anim);

    anim_crossfade_apply(anim);
    return frames;
}
