/* anim_setup_callbacks 0x19cbc0: byte for byte the original's (match_check.py: MATCH, 2026-11-12,
 * anim_end_callback_target is this file's own gp-relative data (OWN), and its store is a volatile view: otherwise
 * this compiler schedules the store first in the call's block and the frame load into its delay slot, where the
 * original has the store in the delay slot).
 * Clears the clump's frame-animation tracks of animations (anim_frame_detach_named_cb), then sets the end
 * callbacks on all its frames (anim_set_end_callbacks_frame); returns whether any was set. */
#include "anim_frames.h"
#include "renderware.h"

OWN(0x411280, void *anim_end_callback_target);   /* anim_frames.h names it; the original reaches it gp-relative, so it is this file's own */

int anim_setup_callbacks(AnimState *anim)
{
    void *clump = anim->clump;

    anim_end_callback_set = 0;
    if (clump) {
        rw_frameanim_for_each_animation(clump, (void *)anim_frame_detach_named_cb, clump);
        /* the store as a volatile view: without it this compiler schedules it
         * first in the block and the frame load into the call's delay slot;
         * the original keeps the store as the last of the three instructions
         * before the call, so it lands in the delay slot */
        *(volatile void **)&anim_end_callback_target = clump;
        RwFrameForAllChildren(*(void **)((char *)clump + 4), (void *)anim_set_end_callbacks_frame, anim);
    }
    return anim_end_callback_set;
}
