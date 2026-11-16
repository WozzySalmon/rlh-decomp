/* anim_pose_bounds 0x19dc90: byte for byte the original's (match_check.py: MATCH, 2026-11-13, one anim_hierarchy
 * call shared by both paths: GCC 2.9 has no cross-jumping, so the goto stays (without it 2 words differ), the
 * min/max copies are written member by member (a struct copy gives ldl/ldr), and first is set after the hierarchy
 * check so its constant sinks into the branch's delay slot).
 * Writes the minimum and maximum corner of the world positions of the hierarchy nodes with ids 1000 to 1104 (a
 * pose's extent). Finds the hierarchy through the instance, or through the clump's skin when there is none. */
#include "anim_hierarchy_types.h"
#include "maths.h"
#include "anim.h"


void anim_pose_bounds(AnimState *anim, RwV3d *min, RwV3d *max)
{
    Hierarchy *hierarchy = anim->interp;
    int first, id;
    RwV3d pos;

    anim_bind_instance = anim->instance;
    if (!anim->instance) {
        if (anim->clump)
            RpClumpForAllAtomics(anim->clump, (void *)anim_find_skin_global_cb, 0);
        if (!anim_bind_instance) {
            if (!hierarchy)
                return;
            /* one anim_hierarchy call for both paths: GCC 2.9 has no cross-jumping, and
               without the goto 2 words differ. */
            goto have_hierarchy;
        }
    }
    hierarchy = anim_hierarchy(anim);
have_hierarchy:
    if (!hierarchy)
        return;
    first = 1;
    for (id = 1000; id <= 1104; id++) {
        int index = rw_hanim_id_to_index(hierarchy, id);

        if (index == -1)
            continue;
        frame_world_position(HIERARCHY_NODE_FRAME(hierarchy, index), &pos);
        if (first) {
            first = 0;
            min->x = pos.x;
            min->y = pos.y;
            min->z = pos.z;
            max->x = pos.x;
            max->y = pos.y;
            max->z = pos.z;
        }
        if (pos.x < min->x) min->x = pos.x; else if (max->x < pos.x) max->x = pos.x;
        if (pos.y < min->y) min->y = pos.y; else if (max->y < pos.y) max->y = pos.y;
        if (pos.z < min->z) min->z = pos.z; else if (max->z < pos.z) max->z = pos.z;
    }
}
