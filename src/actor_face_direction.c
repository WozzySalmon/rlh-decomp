/* actor_face_direction 0x18c268: builds an orientation from a facing `direction` and an `up` axis (the vector read
 * first, which is normalised in place and becomes out->up): side = direction x up; fills out: right = -side, up =
 * the normalised up, at = up x side; *direction gets the same vector as out->at. Returns 0 (nothing written) when
 * up or the side is under 1e-7 long (verified from the disassembly and the replays). */
#include "maths.h"

int actor_face_direction(RwMatrix *out, RwV3d *direction, RwV3d *up)
{
    float dx = up->x, dy = up->y, dz = up->z;
    float len, len2, sx, sy, sz, cx, cy, cz;

    len = vu0_sqrt(dx * dx + dy * dy + dz * dz);
    if (len < 1e-7f)
        return 0;
    cy = direction->z * dx - direction->x * dz;
    cx = direction->y * dz - direction->z * dy;
    cz = direction->x * dy - direction->y * dx;
    len2 = vu0_sqrt(cx * cx + cy * cy + cz * cz);
    if (len2 < 1e-7f)
        return 0;
    sx = cx / len2;
    sz = cz / len2;
    dx = dx / len;
    dy = dy / len;
    sy = cy / len2;
    dz = dz / len;
    up->z = dz;
    up->x = dx;
    up->y = dy;
    direction->x = dy * sz - sy * dz;
    direction->y = -(dx * sz - sx * dz);
    direction->z = dx * sy - sx * dy;
    out->at.x = direction->x;
    out->at.y = direction->y;
    out->at.z = direction->z;
    out->up.x = up->x;
    out->up.y = up->y;
    out->up.z = up->z;
    out->right.x = -sx;
    out->right.y = -sy;
    out->right.z = -sz;
    return 1;
}
