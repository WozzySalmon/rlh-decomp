/* matrix_multiply 0x1b8238: out = b x a for affine 4x4 rows (verified): each
 * row of out is a row of b turned by a (x times a's right row plus y times its
 * up row plus z times its at row), plus a's position for the position row; the
 * w column is set to 0, 0, 0, 1.0. When out is a or b, the original builds the
 * result in a temporary matrix first and copies it (verified: its second path).
 * Written with the small vector helpers of actor_joint_world_matrix, whose stack
 * temporaries the original's words show. Not yet the original's words: our frame
 * is 416 bytes where the original's is 176 (its two paths share their stack
 * temporaries; ours do not), so every stack offset differs (open). */
#include "maths.h"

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

/* r = a through b, by way of a copy: for an r that is a or b. */
static __inline__ void pose_compose_copy(RwMatrix *r, RwMatrix *a, RwMatrix *b)
{
    RwMatrix tmp;

    pose_compose(&tmp, a, b);
    v3_copy(&r->right, &tmp.right);
    v3_copy(&r->up, &tmp.up);
    v3_copy(&r->at, &tmp.at);
    v3_copy(&r->pos, &tmp.pos);
}

void matrix_multiply(RwMatrix *out, RwMatrix *a, RwMatrix *b)
{
    if (out != a && out != b)
        pose_compose(out, b, a);
    else
        pose_compose_copy(out, b, a);
    *(int *)&out->flags = 0;
    *(int *)&out->pad1 = 0;
    *(int *)&out->pad2 = 0;
    *(float *)&out->pad3 = 1.0f;
}
