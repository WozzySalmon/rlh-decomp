/* anim_setup_callbacks 0x19cbc0: clears the clump's frame-animation tracks of animations (anim_frame_detach_named_cb), then sets the end callbacks on all its frames (anim_set_end_callbacks_frame); returns whether any was set. */
#include "anim_frames.h"

void rw_frameanim_for_each_animation(void *clump, void *callback, void *data);   /* 0x219970 */
void RwFrameForAllChildren(void *frame, void *callback, void *data);            /* 0x2433f8 */
void anim_frame_detach_named_cb(void);                                          /* 0x19c820 */
void anim_set_end_callbacks_frame(void);                                        /* 0x19c5e8 */

int anim_setup_callbacks(AnimState *anim)
{
    void *clump = anim->clump;

    anim_end_callback_set = 0;
    if (clump) {
        rw_frameanim_for_each_animation(clump, (void *)anim_frame_detach_named_cb, clump);
        anim_end_callback_target = clump;
        RwFrameForAllChildren(*(void **)((char *)clump + 4), (void *)anim_set_end_callbacks_frame, anim);
    }
    return anim_end_callback_set;
}
