/* actor_build_model_instance 0x191180: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since the
 * matrix is one 8-aligned struct copy, as in actor_change_model, and the animation's group is cleared as an enum).
 * Like actor_change_model, but from a clump instead of a model group (verified from the disassembly): gives the
 * actor an animation record on the first call (cleared, +0x70 = 1, both scales 1.0), frees the old instance, and
 * with a clump makes the instance (model_instance_bounds, which also measures into actor +0x110), clears
 * Actor.model, sets the start record and the root matrix from the attached actor's or the actor's own matrix, then
 * makes the body or sizes the actor from the model. */
#include "attach.h"
#include "gameplay.h"
#include "system.h"
#include "actor_create.h"
#include "anim.h"

/* The model group numbers, as the original types them here (inferred). */
typedef enum ModelGroupId {
    MODEL_GROUP_NONE
} ModelGroupId;

/* The same 64 bytes as a RwMatrix, 8-aligned, so a copy is ld/sd pairs as in the original (actor_change_model's). */
typedef struct AlignedMatrix {
    long align8[0];
    RwMatrix matrix;
} AlignedMatrix;

void actor_build_model_instance(Actor *actor, void *clump)
{
    RwV3d start;
    AlignedMatrix matrix;
    AlignedMatrix *src;

    if (actor->anim == 0) {
        actor->anim = anim_pool_alloc();
        memset(actor->anim, 0, 0x80);
        actor->anim->has_model_flag = 1;
        actor->anim->rate = 1.0f;
        actor->anim->root_scale = 1.0f;
    }
    if (actor->anim->clump != 0)
        model_instance_free(actor->anim);
    if (clump == 0)
        return;
    start.x = 0; start.y = 0; start.z = 0;
    if (actor->attach != 0)
        src = (AlignedMatrix *)path_point_position(actor->attach);
    else
        src = (AlignedMatrix *)&actor->right;
    matrix = *src;
    actor->model = 0;
    /* Cleared as an enum (verified: the class_flags load below passes this store, which it could not if it were an
     * int; the header keeps the int the other users read). */
    *(ModelGroupId *)&actor->anim->group = MODEL_GROUP_NONE;
    actor->anim->clump = model_instance_bounds(actor->anim, &actor->field_110, clump, actor->class_flags);
    anim_init_record(actor->anim, &start);
    anim_set_root_matrix(actor->anim, &matrix.matrix);
    if (actor->body == 0)
        actor_create_body(actor);
    else
        actor_size_from_model(actor);
}
