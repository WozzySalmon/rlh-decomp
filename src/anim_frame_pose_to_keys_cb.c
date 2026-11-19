/* anim_frame_pose_to_keys_cb 0x19c640: byte for byte the original's (match_check.py: MATCH, 2026-11-13, the two
 * tracks as two variables (as one, GCC 2.9 merged its two definitions into a single allocno that outranked the
 * frame and took s1, shifting every later value), and the frame's matrix and translation written inline at their
 * uses so nothing else needs a register).
 * For a frame, writes its current rotation and translation into key 0 of the "to" animation's tracks and into key
 * 1 (the current pose again for the root frame, else key 0 of the "from" animation's track, when it has one); then
 * walks the children with itself. Returns the frame. (Not reached by any replay.) */
#include "anim_frames.h"
#include "renderware.h"

void *anim_frame_pose_to_keys_cb(void *frame, PoseKeysInfo *info)
{
    float quat[4], quat2[4];
    /* one variable per track: GCC 2.9 merges one variable's two definitions into a single allocno,
     * which then outranks the frame and takes its register */
    void *rot_track, *trans_track, *other;
    const char *to = info->to;
    const char *from = info->from;

    rot_track = rw_frameanim_frame_find_rotation_track(frame, to);
    if (rot_track) {
        RtQuatConvertFromMatrix(quat, (char *)frame + 0x10);   /* RwFrame.modelling */
        rw_frameanim_track_set_rotation_key(rot_track, 0, quat);
        other = rw_frameanim_frame_find_rotation_track(frame, from);
        if (other && frame != info->root_frame) {
            rw_frameanim_track_set_rotation_key(rot_track, 1, rw_frameanim_track_get_rotation_key(other, 0));
        } else {
            RtQuatConvertFromMatrix(quat2, (char *)frame + 0x10);
            rw_frameanim_track_set_rotation_key(rot_track, 1, quat2);
        }
    }
    trans_track = rw_frameanim_frame_find_translation_track(frame, to);
    if (trans_track) {
        rw_frameanim_track_set_translation_key(trans_track, 0, (char *)frame + 0x40);   /* RwFrame.modelling.pos */
        other = rw_frameanim_frame_find_translation_track(frame, from);
        if (other && frame != info->root_frame) {
            rw_frameanim_track_set_translation_key(trans_track, 1, rw_frameanim_track_get_translation_key(other, 0));
        } else {
            rw_frameanim_track_set_translation_key(trans_track, 1, (char *)frame + 0x40);
        }
    }
    RwFrameForAllChildren(frame, (void *)anim_frame_pose_to_keys_cb, info);
    return frame;
}

/* anim_frame_stop_named_cb 0x19c7c8 (no export entry: the export folds it into anim_frame_pose_to_keys_cb's
 * range, so it is written here, right after it; the original has two dead words before it, so match_check.py
 * compares it at its own address). The callback anim_clip_start hands rw_frameanim_for_each_animation with the
 * clump as its data: when both the second argument and the clump are set, stops the animation of that name on the
 * clump and returns the animation; otherwise returns 0 (verified from the words; the second argument's role is
 * open). */
void *anim_frame_stop_named_cb(void *animation, void *flag, void *clump)
{
    if (flag && clump) {
        rw_frameanim_stop_named(clump, rw_frameanim_get_name(animation));
        return animation;
    }
    return 0;
}
