/* joint_pose.h: the pose maths actor_joint_world_matrix / actor_joint_world_position share. */
#ifndef JOINT_POSE_H
#define JOINT_POSE_H
#include "rlh.h"
#include "maths.h"
#include "renderware.h"
#include "actor.h"
#include "attach.h"

void frame_copy_matrix(RwMatrix *to, void *from);    /* 0x1073c0: copies the matrix of a frame-style record (args verified, role inferred) */
void *RwMatrixScale(RwMatrix *m, RwV3d *scale, int combine);   /* 0x23c930 */

/* The matrix of the joint frame: its modelling matrix is at +0x10 (RenderWare's RwFrame; verified). */
#define FRAME_MATRIX(frame) ((RwMatrix *)((char *)(frame) + 0x10))

#endif
