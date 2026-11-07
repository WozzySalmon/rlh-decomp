/* anim_clip_start 0x19ced0: stops the model's frame animation (the named one, `name`, or all of them when `name` is 0) and marks the lower clip no longer playing. */
#include "anim_frames.h"

void rw_frameanim_stop_named(void *obj, const char *name);                              /* 0x2198a8 */
void rw_frameanim_for_each_animation(void *clump, void *callback, void *data);        /* 0x219970 */

void anim_clip_start(AnimState *anim, const char *name)
{
    void *clump = anim->clump;

    if (name)
        rw_frameanim_stop_named(clump, name);
    else
        rw_frameanim_for_each_animation(clump, (void *)anim_frame_stop_named_cb, clump);
    anim->playing = 0;
}
