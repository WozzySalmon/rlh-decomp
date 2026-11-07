/* anim_step_locomotion 0x19bc28: the locomotion rates, then the crossfade blend; returns the rates' result. */
#include "anim_hierarchy.h"

int anim_locomotion_rates(AnimState *anim);   /* 0x19b7e0 */

int anim_step_locomotion(AnimState *anim)
{
    int frames = anim_locomotion_rates(anim);

    anim_crossfade_apply(anim);
    return frames;
}
