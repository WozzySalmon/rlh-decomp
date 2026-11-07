/* anim_hierarchy_detach 0x19b478: destroys the hierarchy copies the record holds (live, fade, upper) and clears the record's live, base, fade and upper words. Open: with no hierarchy found the original writes those four zero words through an uninitialised pointer (the caller's s0); not reproduced. */
#include "anim_hierarchy.h"

void anim_hierarchy_detach(AnimState *anim)
{
    Hierarchy *h = anim->interp;
    HierarchyRecord *rec;

    if (anim->instance)
        h = anim_hierarchy(anim);
    if (!h)
        return;
    rec = anim_hierarchy_record_find(h);
    if (rec->live)
        RpHAnimHierarchyDestroy(rec->live);
    if (rec->fade)
        RpHAnimHierarchyDestroy(rec->fade);
    if (rec->upper)
        RpHAnimHierarchyDestroy(rec->upper);
    rec->upper = 0;
    rec->live = 0;
    rec->base = 0;
    rec->fade = 0;
}
