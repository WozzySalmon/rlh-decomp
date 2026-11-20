/* actor_build_model_instance 0x191180: UNCHECKED (match_check.py: NO MATCH, 16 words differ, ours 84 words,
 * original 84; the copy's address and the second copy temporary sit in other registers (ours t0 and v0, the
 * original t1 and v1), and the clump pointer in v1 where the original has t0; 2026-11-20: was a forced match, its
 * register pin dropped by the owner's rule of 2026-11-19). The forced match's notes: the matrix copy's second word
 * goes with no named temporary (the permuter).
 * Like actor_change_model, but from a clump instead of a model group (verified from the disassembly): gives the
 * actor an animation record on the first call (cleared, +0x70 = 1, both scales 1.0), frees the old instance, and
 * with a clump makes the instance (model_instance_bounds, which also measures into actor +0x110), clears
 * Actor.model, sets the start record and the root matrix from the attached actor's or the actor's own matrix,
 * then makes the body or sizes the actor from the model. */
#include "attach.h"
#include "gameplay.h"
#include "system.h"
#include "actor_create.h"
#include "anim.h"

/* The 64 bytes of an RwMatrix, 8-aligned so that whole 8-byte words are ld/sd as in the original. */
typedef union MatrixCopy {
    RwMatrix matrix;
    long w[8];
} MatrixCopy;

void actor_build_model_instance(Actor *actor, void *clump)
{
    RwV3d start;
    MatrixCopy matrix;
    MatrixCopy *src;
    AnimState *anim;
    unsigned int class_flags;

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
        src = (MatrixCopy *)path_point_position(actor->attach);
    else
        src = (MatrixCopy *)&actor->right;
    /* The original copies the 64 bytes as eight ld/sd word pairs whose temporary alternates $2, $3 from the
     * third word on, and $2 does the first two (`ld v0,0` / `ld v0,8`); a 64-byte struct copy here always
     * alternates from the first word, so the copy is written word by word with one temporary pinned to $3,
     * except the second word, copied with no named temporary (found by the permuter, 2026-11-16).
     * The $3 pin is a compiler nudge: nothing else gave the original's $2/$3 pattern. */
    {
        long a;
        long b;

        a = src->w[0]; matrix.w[0] = a;
        matrix.w[1] = src->w[1];   /* copied direct: through a it is scheduled after the call's argument */
        b = src->w[2]; matrix.w[2] = b;
        a = src->w[3]; matrix.w[3] = a;
        b = src->w[4]; matrix.w[4] = b;
        a = src->w[5]; matrix.w[5] = a;
        b = src->w[6]; matrix.w[6] = b;
        a = src->w[7]; matrix.w[7] = a;
    }
    anim = actor->anim;
    class_flags = actor->class_flags;
    actor->model = 0;
    anim->group = 0;
    actor->anim->clump = model_instance_bounds(anim, &actor->field_110, clump, class_flags);
    anim_init_record(actor->anim, &start);
    anim_set_root_matrix(actor->anim, &matrix.matrix);
    if (actor->body == 0)
        actor_create_body(actor);
    else
        actor_size_from_model(actor);
}
