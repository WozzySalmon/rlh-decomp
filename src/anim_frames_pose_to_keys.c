/* anim_frames_pose_to_keys 0x19cc30: UNCHECKED (match_check.py: NO MATCH, 8 words differ, ours 13 words, original 13; same
 * instructions, but the original stores `to` after loading the root frame and `root_frame` in the call's delay slot, with
 * the callback's address built first, and ours schedules the three stores and the address build differently).
 * Walks the child frames of the clump's root frame (clump +4) with anim_frame_pose_to_keys_cb, whose data
 * {from, to, root_frame} is built on the stack from the arguments (verified). The export names this address
 * anim_frames_pose_to_keys. */
#include "anim_frames.h"
#include "renderware.h"

void anim_frames_pose_to_keys(void *clump, const char *from, const char *to, void *root_frame)
{
    PoseKeysInfo info;
    void *frame;

    info.from = from;
    frame = ((void **)clump)[1];
    info.to = to;
    info.root_frame = root_frame;
    RwFrameForAllChildren(frame, anim_frame_pose_to_keys_cb, &info);
}
