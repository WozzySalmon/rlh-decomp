/* anim_hierarchy.h: anim_hierarchy_types.h plus the inline helper some
 * files share. Files that only need the types and prototypes include the
 * types header: this one's static function is built into every file that
 * includes it. */
#ifndef ANIM_HIERARCHY_H
#define ANIM_HIERARCHY_H
#include "anim_hierarchy_types.h"

/* Hangs the upper hierarchy of `rec` on `parent`: its arrays start at its
 * start index in the parent's (verified: the same six stores in six
 * functions). */
static void anim_upper_link(HierarchyRecord *rec, Hierarchy *parent)
{
    Hierarchy *upper = rec->upper;

    if (upper) {
        upper->parent = parent;
        upper->node_info = parent->node_info + upper->start_index * 16;
        upper->matrices = parent->matrices + upper->start_index * 64;
    }
}

extern float unit_axis_x[4] AT(0x341c30);   /* 1, 0, 0, 0 (verified from the image) */
extern Hierarchy *aim_blend_interp AT(0x410224);   /* the interpolator for the aim clips, made on first use (verified) */

#endif
