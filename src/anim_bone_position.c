/* anim_bone_position 0x1c13a0: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Brings the animation's matrices up to date
 * (the instance's hierarchy, else the interpolator) and writes the root
 * frame's world position (its matrix times its parent's) to *out. */
#include "anim_hierarchy_types.h"
#include "renderware.h"

RwV3d *anim_bone_position(RwV3d *out, AnimState *anim)
{
    RwMatrix m;
    void *hier = anim->interp;
    char *frame;

    if (anim->instance)
        hier = anim_hierarchy(anim);
    if (hier)
        RpHAnimHierarchyUpdateMatrices(hier);
    frame = anim->root_frame;
    RwMatrixMultiply(&m, frame + 0x10, *(char **)(frame + 4) + 0x10);
    out->x = m.pos.x;
    out->y = m.pos.y;
    out->z = m.pos.z;
    return out;
}
