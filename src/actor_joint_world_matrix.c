/* actor_joint_world_matrix 0x190468: writes the world matrix of joint `joint` (a frame of the actor's animation)
 * to `out`: from the frame's LTM when the model's use_frame_ltm is set, else the frame's matrix through the
 * model's joint matrix, then through the actor's (or its attachment's) matrix. Returns 0 with no frame or no
 * output (verified). */
#include "joint_pose.h"
#include "renderware.h"

int actor_joint_world_matrix(Actor *actor, int joint, RwMatrix *out)
{
    void *frame = anim_find_frame_by_id(actor->anim, joint);
    ModelBox *box;

    if (frame == 0)
        return 0;
    if (out == 0)
        return 0;
    box = &model_boxes[actor->model];
    if (box->use_frame_ltm == 0) {
        RwMatrix local;
        RwMatrix *parent;

        joint_compose(&local, FRAME_MATRIX(frame), (RwMatrix *)box->joint_matrix);
        if (actor->attach != 0)
            parent = (RwMatrix *)path_point_position(actor->attach);
        else
            parent = (RwMatrix *)&actor->right;
        matrix_multiply(out, parent, &local);
    } else {
        RwMatrix *ltm = (RwMatrix *)RwFrameGetLTM(frame);

        out->right.x = ltm->right.x;
        out->right.y = ltm->right.y;
        out->right.z = ltm->right.z;
        out->up.x = ltm->up.x;
        out->up.y = ltm->up.y;
        out->up.z = ltm->up.z;
        out->at.x = ltm->at.x;
        out->at.y = ltm->at.y;
        out->at.z = ltm->at.z;
        out->pos.x = ltm->pos.x;
        out->pos.y = ltm->pos.y;
        out->pos.z = ltm->pos.z;
    }
    return 1;
}
