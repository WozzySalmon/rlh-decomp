/* anim_upper_bind 0x19b250: byte for byte the original's (match_check.py: MATCH, 2026-11-16, the header's
 * anim_upper_link is written out in the file, since the original has no call: the parent store goes through a
 * pointer (so rec->upper is loaded again), then live->matrices and live->node_info are read before
 * upper->start_index, and upper->matrices is stored before upper->node_info).
 * Binds the upper clip (+0x50) to the model's live hierarchy (and to the upper copy when
 * mode bit 0x10), attaches it to the skin and sets upper_playing; stays 0 when the clip or hierarchy is missing.
 */
#include "anim_hierarchy.h"

void anim_upper_bind(AnimState *anim)
{
    void *instance = anim->instance;
    Hierarchy *h = anim->interp;
    HierarchyRecord *rec;
    Hierarchy *upper, *live;
    char *node_info, *matrices;
    void *clip;

    if (!instance && !h)
        return;
    anim->upper_playing = 0;
    clip = anim_clip_find(anim->group, anim->upper_clip, (ClipRecord **)&anim->upper_record);
    if (!clip)
        return;
    if (instance)
        h = anim_hierarchy(anim);
    if (!h)
        return;
    rec = anim_hierarchy_record_find(h);
    if (anim->upper_mode & ANIM_CROSSFADE)
        rw_interp_set_anim(rec->upper, clip);
    anim_attach_upper_hierarchy(anim, rec->live);
    rw_interp_set_anim(rec->live, clip);
    /* anim_upper_link written out: the original keeps the parent store through
     * a pointer, so rec->upper is loaded again after it. */
    if (rec->upper) {
        live = rec->live;
        *(Hierarchy **)((char *)rec->upper + (int)&((Hierarchy *)0)->parent) = live;
        matrices = live->matrices;
        node_info = live->node_info;
        upper = rec->upper;
        upper->matrices = matrices + upper->start_index * 64;
        upper->node_info = node_info + upper->start_index * 16;
    }
    anim->upper_playing = 1;
}
