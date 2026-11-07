/* anim_crossfade_bind 0x19b680: binds the two crossfade clips (+0x10 and +0x44) to the base and fade hierarchies with the walk and run loop callbacks, plays the first on the live one and attaches it; playing is cleared when a clip is missing, set otherwise. */
#include "anim_hierarchy.h"
#include "anim_walk_cb.h"

void anim_crossfade_bind(AnimState *anim)
{
    void *instance = anim->instance;
    Hierarchy *h = anim->interp;
    HierarchyRecord *rec;
    void *a, *b;

    if (!instance && !h)
        return;
    a = anim_clip_find(anim->group, anim->clip, &anim->record);
    b = anim_clip_find(anim->group, anim->blend_arg, &anim->record);
    if (!a || !b) {
        anim->playing = 0;
        return;
    }
    if (instance)
        h = anim_hierarchy(anim);
    if (h) {
        rec = anim_hierarchy_record_find(h);
        rw_interp_set_anim(rec->base, a);
        RtAnimInterpolatorSetAnimLoopCallBack(rec->base, anim_step_walk_cb, anim);
        rw_interp_set_anim(rec->fade, b);
        RtAnimInterpolatorSetAnimLoopCallBack(rec->fade, anim_step_run_cb, anim);
        anim_attach_upper_hierarchy(anim, rec->live);
        rw_interp_set_anim(rec->live, a);
        anim_upper_link(rec, rec->live);
    }
    anim->playing = 1;
}
