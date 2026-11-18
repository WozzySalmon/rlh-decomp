/* anim_crossfade_bind 0x19b680: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the clips' tests
 * are one if/else with the failure at the end, and the upper link is written out in anim_hierarchy_reset's shape).
 * Binds the two crossfade clips (+0x10 and +0x44) to the base and fade hierarchies with the walk and run loop
 * callbacks, plays the first on the live one and attaches it; playing is cleared when a clip is missing, set
 * otherwise. */
#include "anim_hierarchy.h"
#include "anim_walk_cb.h"

void anim_crossfade_bind(AnimState *anim)
{
    void *instance = anim->instance;
    Hierarchy *h = anim->interp;
    HierarchyRecord *rec;
    Hierarchy *live, *upper;
    char *node_info, *matrices;
    void *a, *b;

    if (!instance && !h)
        return;
    a = anim_clip_find(anim->group, anim->clip, &anim->record);
    b = anim_clip_find(anim->group, anim->blend_arg, &anim->record);
    if (a && b) {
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
            /* anim_upper_link written out: the original keeps the link in its
             * own block and reads both of the parent's arrays before the index. */
            if (rec->upper) {
                live = rec->live;
                *(Hierarchy **)((char *)rec->upper + (int)&((Hierarchy *)0)->parent) = live;
                matrices = live->matrices;
                node_info = live->node_info;
                upper = rec->upper;
                rec->upper->matrices = matrices + upper->start_index * 64;
                rec->upper->node_info = node_info + upper->start_index * 16;
            }
        }
        anim->playing = 1;
    } else {
        anim->playing = 0;
    }
}
