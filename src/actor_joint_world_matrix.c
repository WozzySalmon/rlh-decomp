/* actor_joint_world_matrix 0x190468: writes the world matrix of joint `joint` (a frame of the actor's animation)
 * to `out`: from the frame's LTM when the model record's root_motion word is set, else the frame's matrix through
 * the model record's axis matrix, then through the actor's (or its attachment's) matrix. Returns 0 with no frame
 * or no output (verified).
 *
 * NO MATCH (match_check.py, 2026-11-19: 148 words differ, ours 276 words, original 276; was 271 of 192). What gave
 * the original's shape (verified by match_check):
 * - the model record read from its start (model_records, 0x3650c0), its root_motion word and its axis matrix at
 *   +0x80, and the LTM arm first;
 * - the frame's matrix composed by small vector helpers: each row is its x times the axis matrix's right row
 *   plus its y times the up row plus its z times the at row (each step a stack temporary, as the original's),
 *   the position row plus the position; the four rows through a pointer to the result;
 * - the out test as an if around the work, with return 0 after it.
 * Still different (open): from the end of the first row on, the original loads the axis matrix's right row
 * again for the second row earlier than ours; the rest is the same instructions in another order. */
#include "joint_pose.h"
#include "renderware.h"

static __inline__ void v3_copy(RwV3d *o, RwV3d *v)
{
    o->x = v->x;
    o->y = v->y;
    o->z = v->z;
}

static __inline__ void v3_scale(RwV3d *o, RwV3d *v, float k)
{
    o->x = k * v->x;
    o->y = k * v->y;
    o->z = k * v->z;
}

static __inline__ void v3_add(RwV3d *o, RwV3d *a, RwV3d *b)
{
    o->x = a->x + b->x;
    o->y = a->y + b->y;
    o->z = a->z + b->z;
}

/* o = v turned by m: x times the right row of m plus y times its up row plus z times its at row. */
static __inline__ void v3_rotate(RwV3d *o, RwV3d *v, RwMatrix *m)
{
    RwV3d sum2, sum1, a, b, c;

    v3_scale(&a, &m->right, v->x);
    v3_scale(&b, &m->up, v->y);
    v3_add(&sum1, &a, &b);
    v3_scale(&c, &m->at, v->z);
    v3_add(&sum2, &sum1, &c);
    v3_copy(o, &sum2);
}

/* o = v turned by m, plus the position of m. */
static __inline__ void v3_transform(RwV3d *o, RwV3d *v, RwMatrix *m)
{
    RwV3d sum3, sum2, sum1, a, b, c;

    v3_scale(&a, &m->right, v->x);
    v3_scale(&b, &m->up, v->y);
    v3_add(&sum1, &a, &b);
    v3_scale(&c, &m->at, v->z);
    v3_add(&sum2, &sum1, &c);
    v3_add(&sum3, &sum2, &m->pos);
    v3_copy(o, &sum3);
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
    if (model_records[actor->model].root_motion != 0) {
        RwMatrix *ltm = (RwMatrix *)RwFrameGetLTM(frame);

        v3_copy(&out->right, &ltm->right);
        v3_copy(&out->up, &ltm->up);
        v3_copy(&out->at, &ltm->at);
        v3_copy(&out->pos, &ltm->pos);
    } else {
        RwMatrix local;
        RwMatrix *parent;

        pose_compose(&local, FRAME_MATRIX(frame), (RwMatrix *)model_records[actor->model].frame);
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
