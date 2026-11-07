/* anim_clip_end_cb 0x19c360: the end-of-clip callback of a frame animation. With no animation record it restarts the named track at `time`; otherwise it sets the bound flag, and either stops the lower layer (mode 2) or restarts the track from the clip's loop frame, then re-samples the root and updates the clump by one frame step of the rate. Returns its first argument. */
#include "anim.h"

const char *rw_frameanim_get_name(void *frame);                                            /* 0x219a40 */
void rw_frameanim_start_named(void *obj, const char *name, float time, int loop, int a3);  /* 0x219708: args inferred */
void rw_frameanim_update_clump(void *obj, float step);                                    /* 0x219a48 */
int anim_root_sample(AnimState *anim);                                                     /* 0x19d7f8 */

void *anim_clip_end_cb(void *obj, void *frame, AnimState *anim, float time)
{
    if (!anim) {
        rw_frameanim_start_named(obj, rw_frameanim_get_name(frame), time, 1, 0);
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
        rw_frameanim_start_named(obj, name, time, ((int)anim->mode >> 2 ^ 1) & 1, 0);
    }
    if (anim->root_frame) {
        anim_root_sample(anim);
        rw_frameanim_update_clump(obj, anim->rate * FRAME_TIME);
    }
    return obj;
}
