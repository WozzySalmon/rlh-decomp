/* anim_lip_sync 0x19d4f0: moves the speaking model's jaw for one update from the line's lip levels: takes the 4-bit level of the current step (odd steps average with the next), starts the voice on the first step, then turns the jaw node by level / 15 x 20 degrees x scale (node 3000 about z, about x for model group 0x53; group 0x12 turns nodes 3003 and 3004 by -/+ level / 15 x 40) and updates the hierarchy. Clears the levels when the line ends. */
#include "anim_frames.h"

int voice_over_is_playing(int handle);                      /* 0x155d50 */
int sound_lip_finished(int handle);                         /* 0x155dc8: true while the line is parked, state 6 (verified, findings.md; the export name is misleading) */
int sound_lip_frame(int handle);                            /* 0x155db0: resumes the parked line (sets flag 0x100; verified) */
void *anim_hierarchy(AnimState *anim);                      /* 0x19b028 */
int *anim_hierarchy_record_find(void *interp);              /* 0x19a868 */
int rw_hanim_id_to_index(void *hierarchy, int id);          /* 0x2169c0 */
void anim_key_quat_read(float *out, char *anim, int index);    /* 0x1d1f58 */
void anim_key_quat_write(float *in, char *anim, int index);    /* 0x1d1fd8 */
void RtQuatRotate(float *quat, float *axis, float angle, int combine);   /* 0x26e0b8 */
void RpHAnimHierarchyUpdateMatrices(void *hierarchy);        /* 0x215e00 */

static unsigned int level_at(const unsigned char *levels, unsigned int i)
{
    unsigned int b = levels[i >> 2];

    if (!(i & 2))
        b >>= 4;
    return b & 0xf;
}

void anim_lip_sync(AnimState *anim, LipSync *lip)
{
    unsigned int step, level;
    void *hier;
    int *rec;
    float angle, axis[3], quat[4];
    int node;

    if (!(lip->step < lip->length) || !voice_over_is_playing(lip->handle) || !lip->levels) {
        lip->levels = 0;
        return;
    }
    step = lip->step;
    if (step == 0) {
        if (!sound_lip_finished(lip->handle))
            return;
        sound_lip_frame(lip->handle);
    }
    lip->step = step + 1;
    level = level_at(lip->levels, step);
    if (step & 1)
        level = (level + level_at(lip->levels, step + 1)) >> 1;

    anim_bind_instance = anim->instance;
    hier = anim_hierarchy(anim);
    if (!hier)
        return;
    rec = anim_hierarchy_record_find(hier);
    if (rec[3] && anim->upper_playing)
        hier = (void *)rec[3];

    if (anim->group == 0x12) {
        int node2;

        node = rw_hanim_id_to_index(hier, 3003);
        node2 = rw_hanim_id_to_index(hier, 3004);
        if (node == -1 || node2 == -1)
            return;
        angle = (float)(level & 0xf) / 15.0f * 40.0f * lip->scale;
        axis[0] = 1.0f; axis[1] = 0.0f; axis[2] = 0.0f;
        anim_key_quat_read(quat, hier, node);
        RtQuatRotate(quat, axis, -angle, 2);
        anim_key_quat_write(quat, hier, node);
        anim_key_quat_read(quat, hier, node2);
        RtQuatRotate(quat, axis, angle, 2);
        anim_key_quat_write(quat, hier, node2);
    } else {
        node = rw_hanim_id_to_index(hier, 3000);
        if (node == -1)
            return;
        angle = (float)(level & 0xf) / 15.0f * 20.0f * lip->scale;
        axis[0] = 0.0f; axis[1] = 0.0f; axis[2] = 1.0f;
        if (anim->group == 0x53) {
            axis[0] = 1.0f;
            axis[2] = 0.0f;
        }
        anim_key_quat_read(quat, hier, node);
        RtQuatRotate(quat, axis, angle, 2);
        anim_key_quat_write(quat, hier, node);
    }
    RpHAnimHierarchyUpdateMatrices(hier);
}
