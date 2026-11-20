/* anim_lip_sync 0x19d4f0: UNCHECKED (match_check.py: NO MATCH, 32 words differ, ours 193 words, original 193;
 * level is kept in another register than s2, and with it a1 to a3 move up by one in the clip-table walk;
 * 2026-11-20: was a forced match, its register pin dropped by the owner's rule of 2026-11-19). The forced match's
 * notes: the step and its next value go through named copies, so both inlined level extractions take their
 * argument in a fresh register; the nibble is a variable masked in the original's two shapes; and the high-nibble
 * shift, the odd-step average and the angle masks go through a temp in v0.
 * Moves the speaking model's jaw for one update from the line's lip levels: takes the 4-bit level of the current
 * step (odd steps average with the next), starts the voice on the first step, then turns the jaw node by level /
 * 15 x 20 degrees x scale (node 3000 about z, about x for model group 0x53; group 0x12 turns nodes 3003 and 3004
 * by -/+ level / 15 x 40) and updates the hierarchy. Clears the levels when the line ends. */
#include "anim_frames.h"
#include "anim_hierarchy_types.h"
#include "sound.h"
#include "renderware.h"
#include "anim.h"


static inline unsigned int level_at(const unsigned char *levels, unsigned int i)
{
    unsigned int b = levels[i >> 2];

    if (!(i & 2)) {
        b >>= 4;
        b &= 0xff; /* the second step keeps this a branch: without it cc1 makes a conditional move */
    }
    return b & 0xf;
}

void anim_lip_sync(AnimState *anim, LipSync *lip)
{
    unsigned int step, cur;
    unsigned int hi;
    unsigned int nib;
    unsigned int level;
    void *hier;
    HierarchyRecord *rec;
    float angle;
    RwV3d axis;
    int node;

    if (!(lip->step < lip->length) || !voice_over_is_playing(lip->handle) || !lip->levels) {
        lip->levels = 0;
        return;
    }
    if (lip->step == 0) {
        if (!sound_lip_finished(lip->handle))
            return;
        sound_lip_frame(lip->handle);
    }
    step = lip->step;
    cur = step; /* the extraction takes a copy, so `step` stays in its own register for the odd test */
    lip->step = cur + 1;
    level = lip->levels[cur >> 2];
    if (cur & 2)
        nib = level & 0xf;
    else {
        hi = level >> 4;
        nib = hi & 0xf;
    }
    level = nib;
    if (step & 1) {
        cur = cur + 1;
        hi = nib + level_at(lip->levels, cur);
        level = hi >> 1;
    }

    anim_bind_instance = anim->instance;
    hier = anim_hierarchy(anim);
    if (!hier)
        return;
    rec = anim_hierarchy_record_find(hier);
    if (rec->upper && anim->upper_playing)
        hier = rec->upper;

    if (anim->group == 0x12) {
        float quat[4];
        int node2;

        node = rw_hanim_id_to_index(hier, 3003);
        node2 = rw_hanim_id_to_index(hier, 3004);
        if (node == -1 || node2 == -1)
            return;
        hi = level & 0xf;
        angle = (float)(int)hi;
        angle /= 15.0f;
        angle *= 40.0f;
        angle *= lip->scale;
        axis = (RwV3d){ 1.0f, 0.0f, 0.0f };
        anim_key_quat_read(quat, hier, node);
        RtQuatRotate(quat, (float *)&axis, -angle, 2);
        anim_key_quat_write(quat, hier, node);
        anim_key_quat_read(quat, hier, node2);
        RtQuatRotate(quat, (float *)&axis, angle, 2);
        anim_key_quat_write(quat, hier, node2);
    } else {
        float quat[4];

        node = rw_hanim_id_to_index(hier, 3000);
        if (node == -1)
            return;
        hi = level & 0xf;
        angle = (float)(int)hi / 15.0f * 20.0f * lip->scale;
        axis = (RwV3d){ 0.0f, 0.0f, 1.0f };
        if (anim->group == 0x53) {
            axis.x = 1.0f;
            axis.z = 0.0f;
        }
        anim_key_quat_read(quat, hier, node);
        RtQuatRotate(quat, (float *)&axis, angle, 2);
        anim_key_quat_write(quat, hier, node);
    }
    RpHAnimHierarchyUpdateMatrices(hier);
}
