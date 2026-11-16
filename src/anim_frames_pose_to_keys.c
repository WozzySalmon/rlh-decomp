/* anim_frames_pose_to_keys 0x19cc30: byte for byte the original's (match_check.py: MATCH, 2026-11-10, since the
 * change decomp-permuter found (its comment in the code)).
 * Walks the child frames of the clump's root frame (clump +4) with anim_frame_pose_to_keys_cb, whose data
 * {from, to, root_frame} is built on the stack from the arguments (verified). The export names this address
 * anim_frames_pose_to_keys. */
#include "anim_frames.h"
#include "renderware.h"

void anim_frames_pose_to_keys(void *clump, const char *from, const char *to, void *root_frame)
{
    PoseKeysInfo info;
    void *frame;

    do { } while (0);   /* nothing, and yet with it the three stores and the callback's address come in the
                           original's order (a macro's leftover there, presumably; decomp-permuter, 2026-11-10) */
    info.from = from;
    frame = ((void **)clump)[1];
    info.to = to;
    info.root_frame = root_frame;
    RwFrameForAllChildren(frame, anim_frame_pose_to_keys_cb, &info);
}
