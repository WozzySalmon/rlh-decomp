/* anim_frame_detach_named_cb 0x19c820: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * For a frame walk: when a frame animation is given, detaches from it the animation named like the frame's.
 * Returns the frame. */
#include "anim.h"
#include "renderware.h"


void *anim_frame_detach_named_cb(void *frame, void *unused, void *obj)
{
    if (obj)
        rw_frameanim_detach_animation(obj, rw_frameanim_get_name(frame));
    return frame;
}
