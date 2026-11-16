/* anim_clip_start 0x19ced0: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Stops the model's frame animation (the named one, `name`, or all of them when `name` is 0) and marks the lower
 * clip no longer playing. */
#include "anim_frames.h"
#include "renderware.h"


void anim_clip_start(AnimState *anim, const char *name)
{
    void *clump = anim->clump;

    if (name)
        rw_frameanim_stop_named(clump, name);
    else
        rw_frameanim_for_each_animation(clump, (void *)anim_frame_stop_named_cb, clump);
    anim->playing = 0;
}
