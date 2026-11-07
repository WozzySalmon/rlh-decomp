/* anim_crossfade_start 0x19b0f0: starts the lower clip as a crossfade: the new clip (+0x10) goes on the record's fade hierarchy (from the loop frame when mode bit 0x40) and on the live one, which gets attached to the skin; playing is set (cleared when the clip is missing). */
#include "anim_hierarchy.h"

void anim_crossfade_start(AnimState *anim)
{
    void *instance = anim->instance;
    Hierarchy *h = anim->interp;
    HierarchyRecord *rec;
    void *clip;

    if (!instance && !h)
        return;
    clip = anim_clip_find(anim->group, anim->clip, 0);
    if (!clip) {
        anim->playing = 0;
        return;
    }
    if (instance)
        h = anim_hierarchy(anim);
    if (h) {
        rec = anim_hierarchy_record_find(h);
        rw_interp_set_anim(rec->fade, clip);
        if (anim->mode & ANIM_FROM_LOOP)
            RtAnimInterpolatorSetCurrentTime(rec->fade, (float)anim->record->loop_frame * FRAME_TIME);
        anim_attach_upper_hierarchy(anim, rec->live);
        rw_interp_set_anim(rec->live, clip);
        anim_upper_link(rec, rec->live);
    }
    anim->playing = 1;
}
