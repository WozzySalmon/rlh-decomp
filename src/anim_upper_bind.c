/* anim_upper_bind 0x19b250: binds the upper clip (+0x50) to the model's live hierarchy (and to the upper copy when
 * mode bit 0x10), attaches it to the skin and sets upper_playing; stays 0 when the clip or hierarchy is missing.
 */
#include "anim_hierarchy.h"

void anim_upper_bind(AnimState *anim)
{
    void *instance = anim->instance;
    Hierarchy *h = anim->interp;
    HierarchyRecord *rec;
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
    anim_upper_link(rec, rec->live);
    anim->upper_playing = 1;
}
