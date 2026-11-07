/* anim_upper_loop_cb 0x19ad88: the upper clip's loop callback. Marks the upper mode bound (0x200); a play-once clip (bit 2) stops; a looping one restarts at the record's loop frame (counter and interpolator time). Returns the interpolator. */
#include "anim_hierarchy.h"

void *anim_upper_loop_cb(void *interp_arg, AnimState *anim)
{
    Hierarchy *interp = interp_arg;
    unsigned int loop;

    if (!anim)
        return interp;
    anim_hierarchy_record_find(interp);   /* result unused (verified) */
    anim->upper_mode |= 0x200;
    if (anim->upper_mode & ANIM_FRAME_LIMIT) {
        anim->upper_playing = 0;
        return interp;
    }
    loop = ((ClipRecord *)anim->upper_record)->loop_frame;
    anim->upper_frame = loop;
    if (loop)
        RtAnimInterpolatorSetCurrentTime(interp, (float)loop * FRAME_TIME);
    return interp;
}
