/* anim_root_sample 0x19d7f8: updates the hierarchy's matrices (when the record has an instance or interpolator), multiplies the root frame's matrix with its parent's, and stores the product's position as the root's last sampled position (root_pos). */
#include "anim.h"

void *anim_hierarchy(AnimState *anim);                      /* 0x19b028 */
void RpHAnimHierarchyUpdateMatrices(void *hierarchy);        /* 0x215e00 */
void RwMatrixMultiply(RwMatrix *dst, void *a, void *b);      /* 0x23d018: args inferred */

void anim_root_sample(AnimState *anim)
{
    RwMatrix m;
    char *frame;

    if (anim->instance || anim->interp) {
        void *hier = anim->interp;

        if (anim->instance)
            hier = anim_hierarchy(anim);
        if (hier)
            RpHAnimHierarchyUpdateMatrices(hier);
    }
    frame = anim->root_frame;
    RwMatrixMultiply(&m, frame + 0x10, *(char **)(frame + 4) + 0x10);
    anim->root_pos.x = m.pos.x;
    anim->root_pos.y = m.pos.y;
    anim->root_pos.z = m.pos.z;
}
