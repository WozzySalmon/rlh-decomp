/* matrix_multiply 0x1b8238: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since each helper call
 * sits in a block of its own, so the calls share their stack temporaries, and the helpers read all three parts
 * first).
 * Out = b x a for affine 4x4 rows (verified): each row of out is a row of b turned by a (x times a's right row plus
 * y times its up row plus z times its at row), plus a's position for the position row; the w column is set to 0, 0,
 * 0, 1.0. When out is a or b, the original builds the result in a temporary matrix first and copies it (verified:
 * its second path). */
#include "maths.h"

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

void matrix_multiply(RwMatrix *out, RwMatrix *a, RwMatrix *b)
{
    if (out != a && out != b) {
        { v3_rotate(&out->right, &b->right, a); }
        { v3_rotate(&out->up, &b->up, a); }
        { v3_rotate(&out->at, &b->at, a); }
        { v3_transform(&out->pos, &b->pos, a); }
    } else {
        RwMatrix tmp;

        { v3_rotate(&tmp.right, &b->right, a); }
        { v3_rotate(&tmp.up, &b->up, a); }
        { v3_rotate(&tmp.at, &b->at, a); }
        { v3_transform(&tmp.pos, &b->pos, a); }
        v3_copy(&out->right, &tmp.right);
        v3_copy(&out->up, &tmp.up);
        v3_copy(&out->at, &tmp.at);
        v3_copy(&out->pos, &tmp.pos);
    }
    *(int *)&out->flags = 0;
    *(int *)&out->pad1 = 0;
    *(int *)&out->pad2 = 0;
    *(float *)&out->pad3 = 1.0f;
}
