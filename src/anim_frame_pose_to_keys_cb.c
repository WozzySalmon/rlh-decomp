/* anim_frame_pose_to_keys_cb 0x19c640: for a frame, writes its current rotation and translation into key 0 of the "to" animation's tracks and into key 1 (the current pose again for the root frame, else key 0 of the "from" animation's track, when it has one); then walks the children with itself. Returns the frame. (Not reached by any replay.) */
#include "anim.h"

/* The walk's data, built by anim_clump_pose_to_keys (verified from its caller). */
typedef struct PoseKeysInfo {
    const char *from;            /* +0x00 the animation whose key 0 becomes key 1 (anim_clip_special_rate's name) */
    const char *to;              /* +0x04 the animation written ("blend") */
    void *root_frame;            /* +0x08 the root frame, which uses its own pose for both keys */
} PoseKeysInfo;

void *rw_frameanim_frame_find_rotation_track(void *frame, const char *name);                       /* 0x219b90 */
void *rw_frameanim_frame_find_translation_track(void *frame, const char *name);                    /* 0x219b00 */
void RtQuatConvertFromMatrix(float *quat, void *matrix);                                           /* 0x26e4d0 */
void rw_frameanim_track_set_rotation_key(void *track, int index, void *quat);                      /* 0x219e80 */
void *rw_frameanim_track_get_rotation_key(void *track, int index);                                 /* 0x219f20 */
void rw_frameanim_track_set_translation_key(void *track, int index, void *position);               /* 0x219e20 */
void *rw_frameanim_track_get_translation_key(void *track, int index);                              /* 0x219ee0 */
void *RwFrameForAllChildren(void *frame, void *callback, void *data);                              /* 0x2433f8 */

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
