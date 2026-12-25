/* actor_joint_world_matrix 0x190468: byte for byte the original's (match_check.py: MATCH, 2026-11-25).
 * Writes the world matrix of joint `joint` (a frame of the actor's animation) to `out`: from the frame's LTM when
 * the model record's root_motion word is set, else the frame's matrix through the model record's axis matrix, then
 * through the actor's (or its attachment's) matrix. Returns 0 with no frame or no output (verified). */
#include "joint_pose.h"
#include "renderware.h"

/* o = v turned by m: x times the right row of m plus y times its up row plus z times its at row. */
static __inline__ void v3_rotate(RwV3d *o, RwV3d *v, RwMatrix *m)
{
    RwV3d sum2, sum1, a, b, c;

    times_vec3(&a, &m->right, v->x);
    times_vec3(&b, &m->up, v->y);
    add_vec3_each(&sum1, &a, &b);
    times_vec3(&c, &m->at, v->z);
    add_vec3_each(&sum2, &sum1, &c);
    copy_vec3(o, &sum2);
}

/* o = v turned by m, plus the position of m. */
static __inline__ void v3_transform(RwV3d *o, RwV3d *v, RwMatrix *m)
{
    RwV3d sum3, sum2, sum1, a, b, c;

    times_vec3(&a, &m->right, v->x);
    times_vec3(&b, &m->up, v->y);
    add_vec3_each(&sum1, &a, &b);
    times_vec3(&c, &m->at, v->z);
    add_vec3_each(&sum2, &sum1, &c);
    add_vec3_each(&sum3, &sum2, &m->pos);
    copy_vec3(o, &sum3);
}

/* r = the rows of a through b: three turned rows and the moved position row (verified: the float operations). */
static __inline__ void pose_compose(RwMatrix *r, RwMatrix *a, RwMatrix *b)
{
    v3_rotate(&r->right, &a->right, b);
    v3_rotate(&r->up, &a->up, b);
    v3_rotate(&r->at, &a->at, b);
    v3_transform(&r->pos, &a->pos, b);
}

int actor_joint_world_matrix(Actor *actor, int joint, RwMatrix *out)
{
    void *frame = anim_find_frame_by_id(actor->anim, joint);

    if (frame == 0)
        return 0;
    if (out != 0) {
        if ((model_records + actor->model)->root_motion != 0) {
            RwMatrix *ltm = (RwMatrix *)RwFrameGetLTM(frame);

            copy_vec3(&out->right, &ltm->right);
            copy_vec3(&out->up, &ltm->up);
            copy_vec3(&out->at, &ltm->at);
            copy_vec3(&out->pos, &ltm->pos);
        } else {
            RwMatrix local;
            RwMatrix *parent;

            pose_compose(&local, FRAME_MATRIX(frame), (RwMatrix *)(model_records + actor->model)->frame);
            if (actor->attach != 0)
                parent = (RwMatrix *)path_point_position(actor->attach);
            else
                parent = (RwMatrix *)&actor->right;
            matrix_multiply(out, parent, &local);
        }
        return 1;
    }
    return 0;
}
