/* actor_change_model 0x190f78: gives the actor a model group: makes its
 * animation record on the first change, frees the old instance, asks the
 * actor (message 0x75) about the group's scale, makes the new instance
 * and root matrix, then sizes the actor or makes its body. */
#include "attach.h"
#include "gameplay.h"
#include "system.h"

void *memset(void *s, int c, unsigned int n);
void actor_create_body(Actor *actor);     /* 0x18b1f8 */
void actor_size_from_model(Actor *actor); /* 0x18cb40 */

#define MSG_MODEL_SCALE 0x75   /* the actor may change the scale (inferred) */
#define ACTOR_FLAGS_LIVE 0xf0000000u   /* the flags the original tests before making a body (meaning open) */
#define KIND_MODEL_KEEP 0x44   /* with model 0 this kind keeps its flags (open) */

void actor_change_model(Actor *actor, int model)
{
    AnimState *anim = actor->anim;
    RwV3d start;
    RwMatrix matrix;
    RwMatrix *src;
    float scale;

    if (anim == 0) {
        anim = anim_pool_alloc();
        actor->anim = anim;
        memset(anim, 0, 0x80);
        anim = actor->anim;
        anim->has_model_flag = 1;
        anim->root_scale = 1.0f;
        anim->rate = 1.0f;
    }
    if (anim->clump != 0) {
        model_instance_free(anim);
        anim = actor->anim;
    }
    actor->model = model;
    anim->group = model;
    scale = model_groups[model].scale;
    actor_send_message(actor, actor, MSG_MODEL_SCALE, (int)&scale, 0);
    if ((double)(scale > 1.0f ? scale - 1.0f : 1.0f - scale) > 0.000001)
        actor->model_scale = scale;
    else
        actor->model_scale = 0;

    if (model == 0) {
        if (actor->kind != KIND_MODEL_KEEP)
            actor->flags &= 0xfffffff;
    } else {
        anim = actor->anim;
        anim->clump = anim_model_instance(anim, actor->model, actor->class_flags);
        start.x = 0; start.y = 0; start.z = 0;
        anim_init_record(actor->anim, &start);
        if (actor->attach != 0)
            src = (RwMatrix *)path_point_position(actor->attach);
        else
            src = (RwMatrix *)&actor->right;
        matrix = *src;
        anim_set_root_matrix(actor->anim, &matrix);
        if (actor->body == 0 && (actor->flags & ACTOR_FLAGS_LIVE) != 0)
            actor_create_body(actor);
        else
            actor_size_from_model(actor);
    }
}
