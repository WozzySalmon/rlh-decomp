/* actor_face_direction 0x18c268: byte for byte the original's (match_check.py: MATCH, 2026-11-22).
 * Builds an orientation from a facing `direction` and an `up` axis (the vector read first, which is normalised in
 * place and becomes out->up): side = direction x up; fills out: right = -side, up = the normalised up,
 * at = up x side; *direction gets the same vector as out->at. Returns 0 (nothing written) when the up axis or the
 * side is shorter than 1e-7 (verified from the two guarded exits). */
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

int actor_face_direction(RwMatrix *out, RwV3d *direction, RwV3d *up)
{
    float len, len2;
    RwV3d side, tmp;

    len = v3_length(up);
    if (len < 1e-7f)
        return 0;
    v3_cross(&side, direction, up);
    len2 = v3_length(&side);
    if (len2 < 1e-7f)
        return 0;
    up->x /= len;
    up->y /= len;
    up->z /= len;
    side.x /= len2;
    side.y /= len2;
    side.z /= len2;
    v3_cross_det(&tmp, up, &side);
    /* nudge: z, y, x store order matches the original */
    direction->z = tmp.z;
    direction->y = tmp.y;
    direction->x = tmp.x;
    v3_copy(&out->at, direction);
    v3_copy(&out->up, up);
    v3_neg(&tmp, &side);
    v3_copy(&out->right, &tmp);
    return 1;
}
