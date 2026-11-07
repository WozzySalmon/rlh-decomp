/* anim_pose_bounds 0x19dc90: writes the minimum and maximum corner of the world positions of the hierarchy nodes with ids 1000 to 1104 (a pose's extent). Finds the hierarchy through the instance, or through the clump's skin when there is none. */
#include "anim.h"
#include "maths.h"

typedef struct BoundsHierarchy { char unknown_00[0x30]; struct { char unknown_00[0x0c]; void *frame; } *nodes; } BoundsHierarchy;

void *anim_find_skin_global_cb(void *atomic, void *data);
void *RpClumpForAllAtomics(void *clump, void *callback, void *data);
BoundsHierarchy *anim_hierarchy(AnimState *anim);
int rw_hanim_id_to_index(BoundsHierarchy *hierarchy, int id);
void frame_world_position(void *frame, RwV3d *out);

void anim_pose_bounds(AnimState *anim, RwV3d *min, RwV3d *max)
{
    BoundsHierarchy *hierarchy = anim->interp;
    int first = 1, id;
    RwV3d pos;

    anim_bind_instance = anim->instance;
    if (!anim->instance) {
        if (anim->clump)
            RpClumpForAllAtomics(anim->clump, anim_find_skin_global_cb, 0);
        if (anim_bind_instance)
            hierarchy = anim_hierarchy(anim);
        else if (!hierarchy)
            return;
    } else {
        hierarchy = anim_hierarchy(anim);
    }
    if (!hierarchy)
        return;
    for (id = 1000; id <= 1104; id++) {
        int index = rw_hanim_id_to_index(hierarchy, id);

        if (index == -1)
            continue;
        frame_world_position(hierarchy->nodes[index].frame, &pos);
        if (first) {
            first = 0;
            *min = pos;
            *max = pos;
        }
        if (pos.x < min->x) min->x = pos.x; else if (max->x < pos.x) max->x = pos.x;
        if (pos.y < min->y) min->y = pos.y; else if (max->y < pos.y) max->y = pos.y;
        if (pos.z < min->z) min->z = pos.z; else if (max->z < pos.z) max->z = pos.z;
    }
}
