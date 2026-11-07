/* anim_clip_end_cb 0x19c360: the end-of-clip callback of a frame animation. With no animation record it restarts the named track at `time`; otherwise it sets the bound flag, and either stops the lower layer (mode 2) or restarts the track from the clip's loop frame, then re-samples the root and updates the clump by one frame step of the rate. Returns its first argument. */
#include "anim_hierarchy_types.h"
#include "renderware.h"

/* The original drops the start's result: called through a void type, which the build needs for the same register choice (verified: a call that keeps the int result gets a different register for one value). */
#define start_named_dropped ((void (*)(void *, const char *, float, int, int))rw_frameanim_start_named)

void *anim_clip_end_cb(void *obj, void *frame, AnimState *anim, float time)
{
    if (!anim) {
        start_named_dropped(obj, rw_frameanim_get_name(frame), time, 1, 0);
        return obj;
    }
    anim->mode |= ANIM_BOUND;
    if (anim->mode & ANIM_FRAME_LIMIT) {
        anim->playing = 0;
        return obj;
    }
    {
        const char *name = rw_frameanim_get_name(frame);
        unsigned int loop = anim->record->loop_frame;

        anim->frame = loop;
        if (loop)
            time = (float)loop * FRAME_TIME;
        start_named_dropped(obj, name, time, ((int)anim->mode >> 2 ^ 1) & 1, 0);
    }
    if (anim->root_frame) {
        anim_root_sample(anim);
        rw_frameanim_update_clump(obj, anim->rate * FRAME_TIME);
    }
    return obj;
}
