/* anim_set_end_callbacks_frame 0x19c5e8: Sets the end callbacks on all of a frame's animation tracks
 * (anim_set_end_callback), then on its children's, recursively. Returns frame. */
#include "anim.h"
#include "anim_frames.h"
#include "renderware.h"


void *anim_set_end_callbacks_frame(void *frame, void *anim)
{
    rw_frameanim_frame_for_each_track(frame, (void *)anim_set_end_callback, anim);
    RwFrameForAllChildren(frame, (void *)anim_set_end_callbacks_frame, anim);
    return frame;
}
