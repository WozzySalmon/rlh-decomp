/* bfg_glow 0x1059a0: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since it uses
 * actor_joint_world_position's vector helpers, and the effects' vectors sit in blocks of their own, and it is built
 * as C++).
 * The two effect blocks share one frame_set_matrix call (verified: the words). Keeps the BFG's looping glow effects
 * on its model bones: poses the model (the actor's matrix, or its attached point's, through the model's joint
 * matrix, set on the clump's frame), then keeps the glow effect (+0x90 of the data) on bone 3, sized 0.1 + 0.6 x
 * charge, starting it when it has none; and while the overcharge is above 0 keeps the overcharge glow (+0x98) on
 * bone 2, sized by the overcharge, else stops it (verified: disassembly; roles inferred). */
#define BUILT_AS_CXX
#include "bfg.h"
#include "item.h"
#include "joint_pose.h"
#include "light.h"
#include "attach.h"
#include "renderware.h"

/* The same, then RenderWare's update of the matrix's flags. */
static __inline__ void compose_and_update(RwMatrix *r, RwMatrix *a, RwMatrix *b)
{
    compose_matrix(r, a, b);
    RwMatrixUpdate(r);
}

/* A matrix copied 64 bits at a time (verified: the copy's ld and sd). */
typedef struct { long words[8]; } __attribute__((aligned(16))) AlignedMatrix;

void bfg_glow(Actor *actor)
{
    BfgData *d = BFG(actor);

    if (effect_container) {
        void *frame;

        {
            RwMatrix pose;
            AlignedMatrix place;
            RwMatrix turned;

            place = *(AlignedMatrix *)(actor->attach ? path_point_position(actor->attach) : (void *)&actor->right);
            matrix_copy(&turned, (RwMatrix *)&place);
            if (actor->model != 0) {
                compose_and_update(&pose, (RwMatrix *)(model_records + actor->model)->frame, &turned);
            } else {
                frame_copy_matrix(&pose, &turned);
            }
            {
                void *clump = actor->anim->clump;

                RwFrameTransform(((void **)clump)[1], &pose, 0);
                anim_reset_skins(clump);
            }
        }
        frame = anim_find_frame_by_id(actor->anim, 3);
        if (frame) {
            PaddedVec at;

            frame_world_position(frame, &at.v);
            if (d->glow_effect == -1) {
                d->glow_effect = effect_start(actor, effect_container->bfg_glow_effect, &at.v, 0, 0.1f, 0);
            } else {
                int handle = d->glow_effect;
                RwMatrix m;

                frame_set_matrix((RwMatrix *)(actor->attach ? path_point_position(actor->attach) : (void *)&actor->right), &m);
                m.pos = at.v;
                RwMatrixUpdate(&m);
                effect_set_matrix(handle, &m);
                effect_set_scale(handle, d->charge * 0.6f + 0.1f);
            }
        }
        if (d->overcharge > 0.0f) {
            frame = anim_find_frame_by_id(actor->anim, 2);
            if (frame) {
                PaddedVec at;

                frame_world_position(frame, &at.v);
                if (d->overcharge_effect == -1) {
                    if (effect_container)
                        d->overcharge_effect = effect_start(actor, effect_container->bfg_glow_effect, &at.v, 0, 0.1f, 0);
                } else {
                    int handle = d->overcharge_effect;
                    RwMatrix m;

                    frame_set_matrix((RwMatrix *)(actor->attach ? path_point_position(actor->attach) : (void *)&actor->right), &m);
                    m.pos = at.v;
                    RwMatrixUpdate(&m);
                    effect_set_matrix(handle, &m);
                    effect_set_scale(handle, d->overcharge);
                }
            }
        } else if (d->overcharge_effect >= 0) {
            effect_stop(d->overcharge_effect, 1);
            d->overcharge_effect = -1;
        }
    }
}
