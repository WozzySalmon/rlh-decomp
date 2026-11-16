/* model_instance_free 0x1c1ce0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since a
 * ModelRecord pointer local keeps the record's field offset in the load, 92(a0), instead of folding it into the
 * base).
 * Frees an actor's model instance: takes one from its group's user count, removes the clump from the collision
 * world, frees the animation hierarchy, destroys the clump and clears anim->clump. */
#include "model.h"
#include "collision.h"
#include "anim.h"


void model_instance_free(AnimState *anim)
{
    void *clump;

    if (anim->group) {
        ModelRecord *rec = &model_records[anim->group];
        rec->user_count--;
    }
    clump = anim->clump;
    RpWorldRemoveClump(collision_world, clump);
    anim_free_hierarchy(anim);
    RpClumpDestroy(clump);
    anim->clump = 0;
}
