/* actor_change_model 0x190f78: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the scale is
 * read as a ModelRecord from model_records (0x3650c0, +0x64) with its index written as a byte offset, the
 * difference is __builtin_fabsf (a plain abs.s the scheduler puts in the conversion call's delay slot), and the
 * root matrix is copied through an 8-aligned AlignedMatrix, so the copy is ld/sd pairs).
 * Gives the actor a model group: makes its animation record on the first change, frees the old
 * instance, asks the actor (message 0x75) about the group's scale, makes the new instance and
 * root matrix, then sizes the actor or makes its body. */
#include "attach.h"
#include "gameplay.h"
#include "system.h"
#include "actor_create.h"


#define MSG_MODEL_SCALE 0x75   /* the actor may change the scale (inferred) */
#define ACTOR_FLAGS_LIVE 0xf0000000u   /* the flags the original tests before making a body (meaning open) */
#define KIND_MODEL_KEEP 0x44   /* with model 0 this kind keeps its flags (open) */

/* The same 64 bytes as a RwMatrix, 8-aligned, so a copy is ld/sd pairs as in the original. */
typedef struct AlignedMatrix {
    long align8[0];
    RwMatrix matrix;
} AlignedMatrix;

void actor_change_model(Actor *actor, int model)
{
    RwV3d start;
    AlignedMatrix matrix;
    AlignedMatrix *src;
    float scale;

    if (actor->anim == 0) {
        actor->anim = anim_pool_alloc();
        memset(actor->anim, 0, 0x80);
        actor->anim->has_model_flag = 1;
        actor->anim->rate = 1.0f;
        actor->anim->root_scale = 1.0f;
    }
    if (actor->anim->clump != 0)
        model_instance_free(actor->anim);
    actor->model = model;
    actor->anim->group = model;
    /* The record's base as a byte offset (not model_records[model]) so the scale's +0x64 stays in the load,
     * as in the original's lwc1 100(v0), and GCC puts the index product in v0 and the base in v1. */
    scale = ((ModelRecord *)((char *)model_records + model * 0xc0))->scale;
    actor_send_message(actor, actor, MSG_MODEL_SCALE, (int)&scale, 0);
    if ((double)__builtin_fabsf(scale - 1.0f) > 1e-6)
        actor->model_scale = scale;
    else
        actor->model_scale = 0;

    if (model == 0) {
        if (actor->kind != KIND_MODEL_KEEP)
            actor->flags &= 0xfffffff;
    } else {
        actor->anim->clump = anim_model_instance(actor->anim, actor->model, actor->class_flags);
        start.x = 0; start.y = 0; start.z = 0;
        anim_init_record(actor->anim, &start);
        if (actor->attach != 0)
            src = (AlignedMatrix *)path_point_position(actor->attach);
        else
            src = (AlignedMatrix *)&actor->right;
        matrix = *src;
        anim_set_root_matrix(actor->anim, &matrix.matrix);
        if (actor->body == 0 && (actor->flags & ACTOR_FLAGS_LIVE) != 0)
            actor_create_body(actor);
        else
            actor_size_from_model(actor);
    }
}
