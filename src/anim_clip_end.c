/* anim_clip_end 0x19ac50: the lower clip's loop callback (registered by anim_clip_bind). Marks the record bound (mode bit 0x200); a play-once clip (bit 2) stops; a looping one restarts at the record's loop frame (the frame counter takes it, the interpolator goes to that frame minus one, or to 0 past the end), stepping root motion once; with no loop frame the root position is zeroed. Returns the interpolator. */
#include "anim_hierarchy.h"

void *anim_clip_end(void *interp_arg, AnimState *anim)
{
    Hierarchy *interp = interp_arg;
    unsigned int loop;
    float t;

    if (!anim)
        return interp;
    anim_hierarchy_record_find(interp);   /* result unused (verified: the call is made) */
    anim->mode |= 0x200;
    if (anim->mode & ANIM_FRAME_LIMIT) {
        anim->playing = 0;
        return interp;
    }
    loop = anim->record->loop_frame;
    anim->frame = loop;
    if (loop) {
        t = (float)(loop - 1) * FRAME_TIME;
        if (interp->anim->duration < t)
            t = 0.0f;
        RtAnimInterpolatorSetCurrentTime(interp, t);
        if (anim->root_frame) {
            anim_root_sample(anim);
            RtAnimInterpolatorAddAnimTime(interp, anim->rate * FRAME_TIME);
        }
    } else if (anim->root_frame) {
        /* the original subtracts the position from itself */
        anim->root_pos.x = anim->root_pos.x - anim->root_pos.x;
        anim->root_pos.y = anim->root_pos.y - anim->root_pos.y;
        anim->root_pos.z = anim->root_pos.z - anim->root_pos.z;
    }
    return interp;
}
