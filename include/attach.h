/* attach.h: an actor attached to another (a held item, a rider): the
 * attachment record in actor->attach, the pool it comes from and the
 * model-change calls around it. Offsets are from the disassembly. */
#ifndef ATTACH_H
#define ATTACH_H
#include "rlh.h"
#include "maths.h"
#include "actor.h"

/* Attachment mode flags (+0x00; verified from attach_matrix and
 * path_point_position). */
#define ATTACH_JOINT  0x1   /* follows a joint of the parent's skeleton */
#define ATTACH_PARENT 0x2   /* follows the parent's matrix */
#define ATTACH_FOLLOW 0x4   /* the child's own matrix already is the world one */

/* One attachment: a pool record, actor->attach of the child (verified). */
typedef struct Attach {
    unsigned int flags;          /* +0x00 ATTACH_* */
    int joint;                   /* +0x04 the parent's joint (verified) */
    int depth;                   /* +0x08 nesting: 1, or the parent's attachment's +1 (verified) */
    Actor *child;                /* +0x0c the attached actor (verified) */
    Actor *parent;               /* +0x10 the actor it is attached to (verified) */
    char pad_14[0x0c];           /* +0x14 pads world to 16 bytes (inferred) */
    RwMatrix world;              /* +0x20 the child's world matrix, worked out by attach_world_matrix (verified) */
    RwMatrix parent_matrix;      /* +0x60 the parent's matrix (or joint's), cached by attach_matrix (verified) */
    int in_use;                  /* +0xa0 1 while taken from the pool, 0 once released (verified) */
} Attach;

/* The record pool and the child list (actor +0xa8). */
Attach *attach_pool_alloc(void);                                  /* 0x18af98 */
void actor_list_push(ActorList *list, Actor *actor);                   /* 0x1956c8: adds to the head of a list (inferred) */
void actor_list_unlink(ActorList *list, Actor *actor);                 /* 0x195708 */
int actor_joint_world_matrix(Actor *actor, int joint, RwMatrix *out);   /* 0x190468: nonzero when it wrote the matrix (inferred) */
int anim_has_joint(AnimState *anim, int joint);                   /* 0x19cae8 */

void attach_matrix(Attach *attach);                               /* 0x192418 */
void attach_world_matrix(Attach *attach);                         /* 0x1924f0 */
void attach_world_position(Attach *attach);                       /* 0x192850 */
RwMatrix *path_point_position(void *attach);                      /* 0x192970: the attached actor's world matrix (verified: its definition), not a vector; callers read a row by a cast or an offset  */
void attach_create(Actor *parent, Actor *child, int mode, int joint);   /* 0x192a48 */
void attach_release(Actor *parent, Actor *child);                 /* 0x192ad8 */

/* c carried through the parent's matrix p: a direction, or a point when
 * the parent's position is added last (verified: the float operations of
 * attach_world_matrix and attach_world_position, in order). */
static __inline__ void attach_transform(RwV3d *out, RwV3d *c, RwMatrix *p, int point)
{
    out->x = c->x * p->right.x + c->y * p->up.x + c->z * p->at.x;
    out->y = c->x * p->right.y + c->y * p->up.y + c->z * p->at.y;
    out->z = c->x * p->right.z + c->y * p->up.z + c->z * p->at.z;
    if (point) {
        out->x = out->x + p->pos.x;
        out->y = out->y + p->pos.y;
        out->z = out->z + p->pos.z;
    }
}

/* o = the way the actor faces: its own forward row, or that of the joint it hangs on. */
static __inline__ void actor_forward(RwV3d *o, Actor *a)
{
    if (a->attach)
        copy_vec3(o, &((RwMatrix *)path_point_position(a->attach))->at);
    else
        copy_vec3(o, &a->forward);
}

/* o = the direction to the actor's left: its right row (or that of what it is attached to) turned round. */
static __inline__ void actor_left(RwV3d *o, Actor *a)
{
    if (a->attach)
        neg_vec3(o, (RwV3d *)path_point_position(a->attach));
    else
        neg_vec3(o, &a->right);
}

/* o = the actor's up row, or that of the joint it hangs on. */
static __inline__ void actor_up(RwV3d *o, Actor *a)
{
    if (a->attach)
        copy_vec3(o, &((RwMatrix *)path_point_position(a->attach))->up);
    else
        copy_vec3(o, &a->up);
}

/* Where the actor is: its own position, or that of the joint it hangs on. */
static __inline__ RwV3d *actor_place(Actor *a)
{
    return a->attach ? actor_target_position(a->attach) : &a->pos;
}

/* The three rows of an actor's own matrix from m. */
static __inline__ void actor_set_rows(Actor *actor, RwMatrix *m)
{
    copy_vec3(&actor->right, &m->right);
    copy_vec3(&actor->up, &m->up);
    copy_vec3(&actor->forward, &m->at);
}

/* The actor's model scale on all three axes. */
static __inline__ RwV3d actor_scale_vector(Actor *actor)
{
    RwV3d r = {0.0f, 0.0f, 0.0f};

    r.x = actor->model_scale;
    r.y = actor->model_scale;
    r.z = actor->model_scale;
    return r;
}

/* The actor that holds this one (what it is attached to), 0 when nothing does. */
static __inline__ Actor *holder_of(Actor *a)
{
    if (a->attach)
        return ((Attach *)a->attach)->parent;
    return 0;
}

/* Who a hit comes from: the attacker's holder, else its owner, else itself. */
static __inline__ Actor *hit_source(Actor *attacker)
{
    if (attacker->attach && ((Attach *)attacker->attach)->parent)
        return ((Attach *)attacker->attach)->parent;
    if (attacker->owner)
        return attacker->owner;
    return attacker;
}

/* out = the point c carried through the parent's matrix p: a point by attach_transform's sum, row by row. */
static __inline__ void attach_point(RwV3d *out, RwV3d *c, RwMatrix *p)
{
    RwV3d o, r, s, px, py, pz;

    times_vec3(&px, &p->right, c->x);
    times_vec3(&py, &p->up, c->y);
    add_vec3(&s, &px, &py);
    times_vec3(&pz, &p->at, c->z);
    add_vec3(&r, &s, &pz);
    add_vec3(&o, &r, &p->pos);
    copy_vec3(out, &o);
}

#endif
