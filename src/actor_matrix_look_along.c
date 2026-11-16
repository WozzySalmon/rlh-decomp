/* actor_matrix_look_along 0x18c0a0: builds an orientation looking along `forward` with `up` as a hint: side =
 * forward x up, up = side x forward. Normalises *forward in place and overwrites *up with the new up. Fills m:
 * right = -side, up = new up, at = forward. Returns 0 (nothing written) when forward or the side is under 1e-7
 * long (verified). */
#include "maths.h"

int actor_matrix_look_along(RwMatrix *m, RwV3d *forward, RwV3d *up)
{
    float fx = forward->x, fy = forward->y, fz = forward->z;
    float len, len2, sx, sy, sz, cx, cy, cz;

    len = vu0_sqrt(fx * fx + fy * fy + fz * fz);
    if (len < 1e-7f)
        return 0;
    cx = fy * up->z - fz * up->y;
    cy = fz * up->x - fx * up->z;
    cz = fx * up->y - fy * up->x;
    len2 = vu0_sqrt(cx * cx + cy * cy + cz * cz);
    if (len2 < 1e-7f)
        return 0;
    sz = cz / len2;
    sx = cx / len2;
    sy = cy / len2;
    fz = fz / len;
    forward->z = fz;
    fx = fx / len;
    fy = fy / len;
    forward->x = fx;
    forward->y = fy;
    up->z = sx * fy - fx * sy;
    up->y = -(sx * fz - fx * sz);
    up->x = sy * fz - fy * sz;
    m->at.x = forward->x;
    m->at.y = forward->y;
    m->at.z = forward->z;
    m->up.x = up->x;
    m->up.y = up->y;
    m->up.z = up->z;
    m->right.x = -sx;
    m->right.y = -sy;
    m->right.z = -sz;
    return 1;
}
