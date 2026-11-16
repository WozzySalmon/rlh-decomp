/* bfg_glow 0x1059a0: UNCHECKED (match_check.py: NO MATCH, 342 words differ, ours 315 words, original 375; the
 * original composes the model's joint matrix with the actor's through RwV3d temporaries (three scaled copies of a
 * matrix row stored to the stack, then added) that a flat expression does not give; the effect calls, bones and
 * handles follow the original's order).
 * Keeps the BFG's looping glow effects on its model bones: poses the model (the actor's matrix, or its attached
 * point's, through the model's joint matrix, set on the clump's frame), then keeps the glow effect (+0x90 of the data)
 * on bone 3, sized 0.1 + 0.6 x charge, starting it when it has none; and while the overcharge is above 0 keeps the
 * overcharge glow (+0x98) on bone 2, sized by the overcharge, else stops it (verified: disassembly; roles inferred). */
#include "bfg.h"
#include "item.h"
#include "joint_pose.h"
#include "light.h"
#include "attach.h"
#include "renderware.h"

#define CONTAINER_WORD(off) (*(int *)(ACTOR_DATA(effect_container) + (off)))

void bfg_glow(Actor *actor)
{
    BfgData *d = BFG(actor);
    RwMatrix pose;
    BfgAlignedMatrix copy;
    RwMatrix matrix;
    BfgAlignedMatrix *src;
    RwV3d pos;
    void *frame;
    void *clump;
    RwMatrix *mat;
    int handle;

    if (effect_container) {
        if (actor->attach)
            src = (BfgAlignedMatrix *)path_point_position(actor->attach);
        else
            src = (BfgAlignedMatrix *)&actor->right;
        copy = *src;
        matrix_copy(&matrix, &copy.matrix);
        if (actor->model) {
            joint_compose(&pose, (RwMatrix *)model_boxes[actor->model].joint_matrix, &matrix);
            RwMatrixUpdate(&pose);
        } else {
            frame_copy_matrix(&pose, &matrix);
        }
        clump = actor->anim->clump;
        RwFrameTransform(((void **)clump)[1], &pose, 0);
        anim_reset_skins(clump);
        frame = anim_find_frame_by_id(actor->anim, 3);
        if (frame) {
            frame_world_position(frame, &pos);
            handle = d->glow_effect;
            if (handle == -1) {
                d->glow_effect = effect_start(actor, CONTAINER_WORD(56), 0.1f, &pos, 0, 0);
            } else {
                mat = &pose;
                if (actor->attach)
                    frame_set_matrix((RwMatrix *)path_point_position(actor->attach), mat);
                else
                    frame_set_matrix((RwMatrix *)&actor->right, mat);
                mat->pos = pos;
                RwMatrixUpdate(mat);
                effect_set_matrix(handle, mat);
                effect_set_scale(handle, d->charge * 0.6f + 0.1f);
            }
        }
        if (d->overcharge > 0.0f) {
            frame = anim_find_frame_by_id(actor->anim, 2);
            if (frame) {
                frame_world_position(frame, &pos);
                handle = d->overcharge_effect;
                if (handle == -1) {
                    if (effect_container)
                        d->overcharge_effect = effect_start(actor, CONTAINER_WORD(56), 0.1f, &pos, 0, 0);
                } else {
                    mat = &pose;
                    if (actor->attach)
                        frame_set_matrix((RwMatrix *)path_point_position(actor->attach), mat);
                    else
                        frame_set_matrix((RwMatrix *)&actor->right, mat);
                    mat->pos = pos;
                    RwMatrixUpdate(mat);
                    effect_set_matrix(handle, mat);
                    effect_set_scale(handle, d->overcharge);
                }
            }
        } else if (d->overcharge_effect >= 0) {
            effect_stop(d->overcharge_effect, 1);
            d->overcharge_effect = -1;
        }
    }
}
