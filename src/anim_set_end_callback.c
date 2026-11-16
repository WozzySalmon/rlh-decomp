/* anim_set_end_callback 0x19c548: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Attaches an end callback to the frame animation track `obj`: the upper layer's (anim_upper_end_cb) when the
 * track's name is "blend", else anim_clip_end_cb, with the record as its data. Returns obj. */
#include "anim_frames.h"
#include "anim.h"
#include "renderware.h"
#include "system.h"


void *anim_set_end_callback(void *obj, AnimState *anim)
{
    const char *name = rw_frameanim_track_get_name(obj);

    if (strcasecmp(name, anim_upper_track_name) == 0)
        rw_frameanim_attach_animation(anim_end_callback_target, name, (void *)anim_upper_end_cb, anim);
    else
        rw_frameanim_attach_animation(anim_end_callback_target, name, (void *)anim_clip_end_cb, anim);
    anim_end_callback_set = 1;
    return obj;
}
