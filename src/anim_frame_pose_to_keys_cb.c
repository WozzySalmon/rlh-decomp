/* anim_frame_pose_to_keys_cb 0x19c640: for a frame, writes its current rotation and translation into key 0 of the "to" animation's tracks and into key 1 (the current pose again for the root frame, else key 0 of the "from" animation's track, when it has one); then walks the children with itself. Returns the frame. (Not reached by any replay.) */
#include "anim_frames.h"
#include "renderware.h"

void *anim_frame_pose_to_keys_cb(void *frame, PoseKeysInfo *info)
{
    const char *to = info->to;
    const char *from = info->from;
    void *matrix = (char *)frame + 0x10;      /* the frame's matrix (RwFrame +0x10) */
    void *position = (char *)frame + 0x40;    /* its translation (matrix +0x30) */
    void *track, *other;
    float quat[4], quat2[4];

    track = rw_frameanim_frame_find_rotation_track(frame, to);
    if (track) {
        RtQuatConvertFromMatrix(quat, matrix);
        rw_frameanim_track_set_rotation_key(track, 0, quat);
        other = rw_frameanim_frame_find_rotation_track(frame, from);
        if (other && frame != info->root_frame) {
            rw_frameanim_track_set_rotation_key(track, 1, rw_frameanim_track_get_rotation_key(other, 0));
        } else {
            RtQuatConvertFromMatrix(quat2, matrix);
            rw_frameanim_track_set_rotation_key(track, 1, quat2);
        }
    }
    track = rw_frameanim_frame_find_translation_track(frame, to);
    if (track) {
        rw_frameanim_track_set_translation_key(track, 0, position);
        other = rw_frameanim_frame_find_translation_track(frame, from);
        if (other && frame != info->root_frame)
            rw_frameanim_track_set_translation_key(track, 1, rw_frameanim_track_get_translation_key(other, 0));
        else
            rw_frameanim_track_set_translation_key(track, 1, position);
    }
    RwFrameForAllChildren(frame, (void *)anim_frame_pose_to_keys_cb, info);
    return frame;
}
