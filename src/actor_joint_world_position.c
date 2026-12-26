/* actor_joint_world_position 0x1908b8: Writes the world position of joint `joint` to `out`. While flags2 bit 31 is
 * clear it first rebuilds the model frame from the actor's (or attachment's) matrix through the model's joint matrix,
 * scaled by model_scale when that is above 1e-6, and sets the bit. Then the joint frame's LTM position, or its
 * position through the joint matrix and the actor's matrix. Returns 0 with no animation/clump, frame or output
 * (verified).
 * Written this way to match: it uses actor_joint_world_matrix's vector helpers, each call in a block of its own, and
 * it is built as C++. */
#define BUILT_AS_CXX
#include "joint_pose.h"
#include "renderware.h"
#include "system.h"

int actor_joint_world_position(Actor *actor, int joint, RwV3d *out)
{
    void *frame;

    if (actor->anim == 0 || actor->anim->clump == 0)
        return 0;
    frame = anim_find_frame_by_id(actor->anim, joint);
    if ((int)actor->flags2 >= 0) {
        AlignedMatrix place;
        RwMatrix turned;
        RwMatrix pose;

        place = *(AlignedMatrix *)(actor->attach ? path_point_position(actor->attach) : (void *)&actor->right);
        matrix_copy(&turned, (RwMatrix *)&place);
        if (actor->model != 0) {
            compose_and_update(&pose, (RwMatrix *)(model_records + actor->model)->frame, &turned);
        } else {
            frame_copy_matrix(&pose, &turned);
        }
        if ((double)actor->model_scale > 1e-6) {
            RwV3d scale = actor_scale_vector(actor);

            RwMatrixScale(&pose, &scale, 1);
        }
        RwFrameTransform(*(void **)((char *)actor->anim->clump + 4), &pose, 0);
        actor->flags2 |= 0x80000000;
    }
    if (frame == 0)
        return 0;
    if (out != 0) {
        PaddedVec at;

        if ((model_records + actor->model)->root_motion != 0) {
            copy_vec3(&at.v, &((RwMatrix *)RwFrameGetLTM(frame))->pos);
            copy_vec3(out, &at.v);
        } else {
            {
                PaddedVec local;
                PaddedVec moved;

                copy_vec3(&local.v, &FRAME_MATRIX(frame)->pos);
                { transform_vec3(&moved.v, &local.v, (RwMatrix *)(model_records + actor->model)->frame); }
                copy_vec3(&at.v, &moved.v);
            }
            { transform_vec3(out, &at.v, (RwMatrix *)(actor->attach ? path_point_position(actor->attach) : (void *)&actor->right)); }
        }
        return 1;
    }
    return 0;
}
