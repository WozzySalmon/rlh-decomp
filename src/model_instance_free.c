/* model_instance_free 0x1c1ce0: frees an actor's model instance: takes one from its group's user count, removes the clump from the collision world, frees the animation hierarchy, destroys the clump and clears anim->clump. */
#include "model.h"
#include "collision.h"

void anim_free_hierarchy(AnimState *anim);   /* 0x19bd28 */

void model_instance_free(AnimState *anim)
{
    void *clump;

    if (anim->group)
        model_groups[anim->group].user_count--;
    clump = anim->clump;
    RpWorldRemoveClump(collision_world, clump);
    anim_free_hierarchy(anim);
    RpClumpDestroy(clump);
    anim->clump = 0;
}
