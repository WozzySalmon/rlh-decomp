/* actor_joint_world_position 0x1908b8: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since it
 * uses actor_joint_world_matrix's vector helpers, each call in a block of its own, and it is built as C++).
 * Writes the world position of joint `joint` to `out`. While flags2 bit 31 is clear it first rebuilds the model
 * frame from the actor's (or attachment's) matrix through the model's joint matrix, scaled by model_scale when that
 * is above 1e-6, and sets the bit. Then the joint frame's LTM position, or its position through the joint matrix and
 * the actor's matrix. Returns 0 with no animation/clump, frame or output (verified). */
#define BUILT_AS_CXX
#include "joint_pose.h"
#include "renderware.h"
#include "system.h"

/* A vector as the original keeps one: 16 bytes, the last word unused (inferred: the frame's slots, the actor's fields). */
typedef struct { RwV3d v; float unused; } __attribute__((aligned(16))) PaddedVec;

static __inline__ void v3_copy(RwV3d *o, RwV3d *v)
{
    o->x = v->x;
    o->y = v->y;
    o->z = v->z;
}

static __inline__ void v3_scale(RwV3d *o, RwV3d *v, float k)
{
    float x = k * v->x, y = k * v->y, z = k * v->z;

    o->x = x;
    o->y = y;
    o->z = z;
}

static __inline__ void v3_add(RwV3d *o, RwV3d *a, RwV3d *b)
{
    float x = a->x + b->x, y = a->y + b->y, z = a->z + b->z;

    o->x = x;
    o->y = y;
    o->z = z;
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

/* r = the rows of a through b: three turned rows and the moved position row. */
static __inline__ void pose_compose(RwMatrix *r, RwMatrix *a, RwMatrix *b)
{
    { v3_rotate(&r->right, &a->right, b); }
    { v3_rotate(&r->up, &a->up, b); }
    { v3_rotate(&r->at, &a->at, b); }
    { v3_transform(&r->pos, &a->pos, b); }
}

/* The same, then RenderWare's update of the matrix's flags. */
static __inline__ void compose_and_update(RwMatrix *r, RwMatrix *a, RwMatrix *b)
{
    pose_compose(r, a, b);
    RwMatrixUpdate(r);
}

/* A matrix copied 64 bits at a time (verified: the copy's ld and sd). */
typedef struct { long words[8]; } __attribute__((aligned(16))) AlignedMatrix;

/* The actor's model scale on all three axes. */
static __inline__ RwV3d scale_of(Actor *actor)
{
    RwV3d r = {0.0f, 0.0f, 0.0f};

    r.x = actor->model_scale;
    r.y = actor->model_scale;
    r.z = actor->model_scale;
    return r;
}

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
            RwV3d scale = scale_of(actor);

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
            v3_copy(&at.v, &((RwMatrix *)RwFrameGetLTM(frame))->pos);
            v3_copy(out, &at.v);
        } else {
            {
                PaddedVec local;
                PaddedVec moved;

                v3_copy(&local.v, &FRAME_MATRIX(frame)->pos);
                { v3_transform(&moved.v, &local.v, (RwMatrix *)(model_records + actor->model)->frame); }
                v3_copy(&at.v, &moved.v);
            }
            { v3_transform(out, &at.v, (RwMatrix *)(actor->attach ? path_point_position(actor->attach) : (void *)&actor->right)); }
        }
        return 1;
    }
    return 0;
}
