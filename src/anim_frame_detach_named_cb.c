/* anim_frame_detach_named_cb 0x19c820: for a frame walk: when a frame animation is given, detaches from it the animation named like the frame's. Returns the frame. */
#include "anim.h"

const char *rw_frameanim_get_name(void *frame);                         /* 0x219a40 */
void rw_frameanim_detach_animation(void *obj, const char *name);        /* 0x219268: args inferred */

void *anim_frame_detach_named_cb(void *frame, void *unused, void *obj)
{
    if (obj)
        rw_frameanim_detach_animation(obj, rw_frameanim_get_name(frame));
    return frame;
}
