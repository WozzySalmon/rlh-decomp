/* vec3_reflect 0x1b96e8: byte for byte the original's (match_check.py: MATCH, 2026-11-20, in plain C: the two
 * 16-byte-spaced temporaries, the doubled components in the final sums, and it returns out (maths.h), which is the
 * v0 copy of the output pointer; it was a forced match before, with an empty asm keeping that copy as a dead one).
 * out = n + 2 v (-n . v): v's mirror about n.
 * The result is built in two 12-byte steps, kept 16 bytes apart on the stack. Returns out (inferred from the
 * v0 copy; no caller reads it). */
#include "maths.h"

typedef struct { RwV3d v; int pad; } PaddedV3d;

static __inline__ void reflect_temp1(RwV3d *t, RwV3d *v, RwV3d *n)
{
    float d = -n->x * v->x + -n->y * v->y + -n->z * v->z;
    t->x = v->x * d; t->y = v->y * d; t->z = v->z * d;
}

static __inline__ void reflect_temp2(RwV3d *t2, RwV3d *t1, RwV3d *n, RwV3d *out)
{
    t2->z = t1->z + t1->z;
    t2->y = t1->y + t1->y;
    t2->x = t1->x + t1->x;
    {
        float rz = t2->z + n->z;
        float ry = t2->y + n->y;
        float rx = t2->x + n->x;
        out->z = rz; out->y = ry; out->x = rx;
    }
}

RwV3d *vec3_reflect(RwV3d *out, RwV3d *v, RwV3d *n)
{
    PaddedV3d t[2];

    reflect_temp1(&t[0].v, v, n);
    reflect_temp2(&t[1].v, &t[0].v, n, out);
    return out;
}
