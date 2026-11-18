/* anim_root_sample 0x19d7f8: byte for byte the original's (match_check.py: MATCH, 2026-11-16, since the root
 * position is copied by a file-local __inline__ helper that assigns x, y and z member by member through pointer
 * arguments, which gives the original's x store off the actor and its y and z stores off an addiu'ed pointer base,
 * and its ld ra between the y and z loads).
 * Updates the hierarchy's matrices (when the record has an instance or interpolator),
 * multiplies the root frame's matrix with its parent's, and stores the product's position as the root's last
 * sampled position (root_pos). */
#include "anim_hierarchy_types.h"
#include "renderware.h"

/* A position copied member by member through a pointer (inferred: the original's stores are x off the actor, y
 * and z off a pointer to it, as actor_create_body's and attach_release's copies are). */
static __inline__ void pos_copy(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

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
    pos_copy(&anim->root_pos, &m.pos);
}
