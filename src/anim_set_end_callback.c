/* anim_set_end_callback 0x19c548: attaches an end callback to the frame animation track `obj`: the upper layer's (anim_upper_end_cb) when the track's name is "blend", else anim_clip_end_cb, with the record as its data. Returns obj. */
#include "anim_frames.h"

const char *rw_frameanim_track_get_name(void *obj);   /* 0x219e18 */
int strcasecmp(const char *a, const char *b);         /* 0x28dcf8 */
void rw_frameanim_attach_animation(void *target, const char *name, void *callback, AnimState *anim);   /* 0x218fc8: args inferred */
void anim_upper_end_cb(void);                         /* 0x19c4a0 */
void anim_clip_end_cb(void);                          /* 0x19c360 (its real prototype is in anim_clip_end_cb.c) */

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
