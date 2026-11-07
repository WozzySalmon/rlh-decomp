/* anim_set_end_callbacks_frame 0x19c5e8: sets the end callbacks on all of a frame's animation tracks (anim_set_end_callback), then on its children's, recursively. Returns frame. */
#include "anim.h"

void rw_frameanim_frame_for_each_track(void *frame, void *callback, void *data);   /* 0x219c18 */
void RwFrameForAllChildren(void *frame, void *callback, void *data);               /* 0x2433f8 */
void anim_set_end_callback(void);                                                  /* 0x19c548 (real prototype in its file) */

void *anim_set_end_callbacks_frame(void *frame, void *anim)
{
    rw_frameanim_frame_for_each_track(frame, (void *)anim_set_end_callback, anim);
    RwFrameForAllChildren(frame, (void *)anim_set_end_callbacks_frame, anim);
    return frame;
}
