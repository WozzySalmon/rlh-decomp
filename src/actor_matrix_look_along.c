/* actor_matrix_look_along 0x18c0a0: byte for byte the original's (match_check.py: MATCH, 2026-11-22).
 * Builds an orientation looking along `forward` with `up` as a hint: side = forward x up, up = side x forward.
 * Normalises *forward in place and overwrites *up with the new up. Fills m: right = -side, up = new up,
 * at = forward. Returns 0 (nothing written) when forward or the side is under 1e-7 long (verified). */
#include "maths.h"

static __inline__ float v3_length(RwV3d *v)
{
    return vu0_sqrt(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void v3_cross(RwV3d *out, RwV3d *a, RwV3d *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void v3_cross_det(RwV3d *out, RwV3d *a, RwV3d *b)
{
    out->x = a->y * b->z - b->y * a->z;
    out->y = -(a->x * b->z - b->x * a->z);
    out->z = a->x * b->y - b->x * a->y;
}

static __inline__ void v3_copy(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void v3_neg(RwV3d *out, RwV3d *v)
{
    out->x = -v->x;
    out->y = -v->y;
    out->z = -v->z;
}

int actor_matrix_look_along(RwMatrix *m, RwV3d *forward, RwV3d *up)
{
    float len, len2;
    RwV3d s, t;

    len = v3_length(forward);
    if (len < 1e-7f)
        return 0;
    v3_cross(&s, forward, up);
    len2 = v3_length(&s);
    if (len2 < 1e-7f)
        return 0;
    forward->x /= len;
    forward->y /= len;
    forward->z /= len;
    s.x /= len2;
    s.y /= len2;
    s.z /= len2;
    v3_cross_det(&t, &s, forward);
    /* nudge: z, y, x store order matches the original */
    up->z = t.z;
    up->y = t.y;
    up->x = t.x;
    v3_copy(&m->at, forward);
    v3_copy(&m->up, up);
    v3_neg(&t, &s);
    v3_copy(&m->right, &t);
    return 1;
}
