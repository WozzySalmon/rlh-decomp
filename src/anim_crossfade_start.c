/* anim_crossfade_start 0x19b0f0: byte for byte the original's (match_check.py: MATCH, 2026-11-20, since the clip
 * test is an if/else with the playing store in each arm, the upper link is written out through the parent cast,
 * and the mode bit is in v1 since rw_interp_set_anim returns a value (anim_hierarchy_types.h); in plain C since
 * 2026-11-20, an empty asm before).
 * Starts the lower clip as a crossfade: the new clip (+0x10) goes on the record's fade hierarchy (from the loop
 * frame when mode bit 0x40) and on the live one, which gets attached to the skin; playing is set (cleared when the
 * clip is missing). */
#include "anim_hierarchy.h"

void anim_crossfade_start(AnimState *anim)
{
    void *instance = anim->instance;
    Hierarchy *h = anim->interp;
    HierarchyRecord *rec;
    int from_loop;
    Hierarchy *live, *upper;
    char *node_info, *matrices;
    void *clip;

    if (!instance && !h)
        return;
    clip = anim_clip_find(anim->group, anim->clip, 0);
    if (clip) {
        if (instance)
            h = anim_hierarchy(anim);
        if (h) {
            rec = anim_hierarchy_record_find(h);
            rw_interp_set_anim(rec->fade, clip);
            from_loop = anim->mode & ANIM_FROM_LOOP;
            if (from_loop)
                RtAnimInterpolatorSetCurrentTime(rec->fade, (float)anim->record->loop_frame * FRAME_TIME);
            anim_attach_upper_hierarchy(anim, rec->live);
            rw_interp_set_anim(rec->live, clip);
            /* anim_upper_link written out, as the original has it: the store
             * through the cast is what makes the compiler reload rec->upper
             * for the two stores after it (verified: the words). */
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
