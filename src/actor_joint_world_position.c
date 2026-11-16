/* actor_joint_world_position 0x1908b8: writes the world position of joint `joint` to `out`. While flags2 bit 31 is
 * clear it first rebuilds the model frame from the actor's (or attachment's) matrix through the model's joint
 * matrix, scaled by model_scale when that is above 1e-6, and sets the bit. Then the joint frame's LTM position, or
 * its position through the joint matrix and the actor's matrix. Returns 0 with no animation/clump, frame or output
 * (verified). */
#include "joint_pose.h"
#include "renderware.h"
#include "system.h"

int actor_joint_world_position(Actor *actor, int joint, RwV3d *out)
{
    AnimState *anim = actor->anim;
    char *frame;
    ModelBox *box;

    if (anim == 0)
        return 0;
    if (*(int *)((char *)anim + 4) == 0)
        return 0;
    frame = (char *)anim_find_frame_by_id(anim, joint);
    if ((int)actor->flags2 >= 0) {
        RwMatrix src, m40, m80;
        RwMatrix *source;

        if (actor->attach != 0)
            source = (RwMatrix *)path_point_position(actor->attach);
        else
            source = (RwMatrix *)&actor->right;
        src = *source;
        matrix_copy(&m40, &src);
        if (actor->model == 0) {
            frame_copy_matrix(&m80, &m40);
        } else {
            joint_compose(&m80, (RwMatrix *)model_boxes[actor->model].joint_matrix, &m40);
            RwMatrixUpdate(&m80);
        }
        if ((double)actor->model_scale > 0.000001) {
            RwV3d scale;

            scale.x = actor->model_scale;
            scale.y = actor->model_scale;
            scale.z = actor->model_scale;
            RwMatrixScale(&m80, &scale, 1);
        }
        RwFrameTransform(*(void **)(*(char **)((char *)anim + 4) + 4), &m80, 0);
        actor->flags2 |= 0x80000000;
    }
    if (frame == 0)
        return 0;
    if (out == 0)
        return 0;
    box = &model_boxes[actor->model];
    if (box->use_frame_ltm != 0) {
        RwMatrix *ltm = (RwMatrix *)RwFrameGetLTM(frame);

        out->x = ltm->pos.x;
        out->z = ltm->pos.z;
        out->y = ltm->pos.y;
    } else {
        RwMatrix *b = (RwMatrix *)box->joint_matrix;
        float *fp = (float *)(frame + 0x40);
        RwV3d t;
        RwMatrix *p;

        t.x = fp[0] * b->right.x + fp[1] * b->up.x + fp[2] * b->at.x + b->pos.x;
        t.y = fp[0] * b->right.y + fp[1] * b->up.y + fp[2] * b->at.y + b->pos.y;
        t.z = fp[0] * b->right.z + fp[1] * b->up.z + fp[2] * b->at.z + b->pos.z;
        if (actor->attach != 0)
            p = (RwMatrix *)path_point_position(actor->attach);
        else
            p = (RwMatrix *)&actor->right;
        out->x = t.x * p->right.x + t.y * p->up.x + t.z * p->at.x + p->pos.x;
        out->z = t.x * p->right.z + t.y * p->up.z + t.z * p->at.z + p->pos.z;
        out->y = t.x * p->right.y + t.y * p->up.y + t.z * p->at.y + p->pos.y;
    }
    return 1;
}
