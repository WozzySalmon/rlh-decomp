/* anim_upper_end_cb 0x19c4a0: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * the end-of-clip callback of the upper layer's frame animation track (obj), with the
 * animation record as data. Without a record it returns obj. If the record's mode (+0x18) has bit 8 the clip is done
 * (playing, +0x14, = 0); otherwise it restarts the track at the special rate of the record's clip (+0x10) and sets
 * playing to whether that worked, re-sampling the root when there is a root frame (+0x24). Returns obj (verified from
 * the words; roles inferred). */
#include "anim_hierarchy_types.h"
#include "renderware.h"

void *anim_upper_end_cb(void *obj, void *frame, AnimState *anim, float time)
{
    if (!anim)
        return obj;
    if (anim->mode & 8) {
        anim->playing = 0;
        return obj;
    }
    if (rw_frameanim_start_named(obj, anim_clip_special_rate(anim->clip), time, ((int)anim->mode >> 2 ^ 1) & 1, 0)) {
        anim->playing = 1;
        if (anim->root_frame)
            anim_root_sample(anim);
    } else {
        anim->playing = 0;
    }
    return obj;
}
