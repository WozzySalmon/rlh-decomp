/* joint_pose.h: the pose maths actor_joint_world_matrix / actor_joint_world_position share. */
#ifndef JOINT_POSE_H
#define JOINT_POSE_H
#include "rlh.h"
#include "maths.h"
#include "actor.h"
#include "attach.h"

void *anim_find_frame_by_id(AnimState *anim, int id);    /* 0x19cf88: a joint's frame of the animation's clump, 0 none (verified use) */
void frame_copy_matrix(RwMatrix *to, RwMatrix *from);    /* 0x1073c0: copies the matrix of a frame-style record (args verified, role inferred) */
void RwMatrixUpdate(RwMatrix *m);                        /* 0x23d1a8 */
void *RwMatrixScale(RwMatrix *m, RwV3d *scale, int combine);   /* 0x23c930 */
void *RwFrameTransform(void *frame, RwMatrix *m, int combine); /* 0x2431f0 */

/* The matrix of the joint frame: its modelling matrix is at +0x10 (RenderWare's RwFrame; verified). */
#define FRAME_MATRIX(frame) ((RwMatrix *)((char *)(frame) + 0x10))

/* r = a then b as the game writes it: each of a's rows through b's 3x3,
 * a's position through it plus b's position (verified: the float
 * operations of both functions, in order). */
static __inline__ void joint_compose(RwMatrix *r, RwMatrix *a, RwMatrix *b)
{
    r->right.x = a->right.x * b->right.x + a->right.y * b->up.x + a->right.z * b->at.x;
    r->right.y = a->right.x * b->right.y + a->right.y * b->up.y + a->right.z * b->at.y;
    r->right.z = a->right.x * b->right.z + a->right.y * b->up.z + a->right.z * b->at.z;
    r->up.x = a->up.x * b->right.x + a->up.y * b->up.x + a->up.z * b->at.x;
    r->up.y = a->up.x * b->right.y + a->up.y * b->up.y + a->up.z * b->at.y;
    r->up.z = a->up.x * b->right.z + a->up.y * b->up.z + a->up.z * b->at.z;
    r->at.x = a->at.x * b->right.x + a->at.y * b->up.x + a->at.z * b->at.x;
    r->at.y = a->at.x * b->right.y + a->at.y * b->up.y + a->at.z * b->at.y;
    r->at.z = a->at.x * b->right.z + a->at.y * b->up.z + a->at.z * b->at.z;
    r->pos.x = a->pos.x * b->right.x + a->pos.y * b->up.x + a->pos.z * b->at.x + b->pos.x;
    r->pos.y = a->pos.x * b->right.y + a->pos.y * b->up.y + a->pos.z * b->at.y + b->pos.y;
    r->pos.z = a->pos.x * b->right.z + a->pos.y * b->up.z + a->pos.z * b->at.z + b->pos.z;
}
#endif
