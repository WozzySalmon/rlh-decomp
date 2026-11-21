/* actor_face_direction 0x18c268: UNCHECKED (match_check.py: NO MATCH, 69 words differ, ours 106 words, original
 * 112; plain C puts the up axis in f8/f6/f9 where the original has f8/f9/f6, so the squares, cross products and
 * six divides use other float registers, and ours is still six words short). It was a forced match until
 * 2026-11-20: the owner's rule took out its 16 register pins and eleven empty asms; the pins held those float
 * registers and the fences held the target's issue order.
 * Builds an orientation from a facing `direction` and an `up` axis (the vector read
 * first, which is normalised in place and becomes out->up): side = direction x up; fills out: right = -side, up =
 * the normalised up, at = up x side; *direction gets the same vector as out->at. Returns 0 (nothing written) when
 * the up axis or the side is shorter than 1e-7 (verified from the two guarded exits). */
#include "maths.h"

static __inline__ void dir_store(RwV3d *d, float x, float y, float z)
{
    d->z = z; d->y = y; d->x = x;
}

int actor_face_direction(RwMatrix *out, RwV3d *direction, RwV3d *up)
{
    float ux;
    float uy;
    float uz;
    float t0;
    float t1;
    float t2;
    float len;
    float pz;
    float py;
    float px;
    float sx;
    float sy;
    float sz;
    float qy;
    float qx;
    float qz;
    float s0;
    float rx;
    float ry;
    float rz;
    float nx;
    float ny;
    float nz;
    float ax;
    float ay;
    float az;
    float m1;
    float m2;
    float m3;
    float m4;
    float m5;
    float m6;
    float diff;
    float fr0;
    float fr1;
    float fr2;


    float len2;
    RwMatrix *m = out;
    RwV3d *at;
    RwV3d *upv;
    int ok = 0;
    RwV3d side, tmp;

    uz = up->z; ux = up->x;
    uy = up->y;
    t1 = uy * uy; t0 = ux * ux; t2 = uz * uz;
    len = vu0_sqrt(t1 + t0 + t2);
    if (len < 1e-7f)
        return ok;
    pz = direction->z; py = direction->y; px = direction->x;
    sy = pz * ux - px * uz;
    sx = py * uz - pz * uy;
    sz = px * uy - py * ux;
    qy = sy * sy; side.y = sy;
    qx = sx * sx; side.x = sx;
    qz = sz * sz; side.z = sz;
    s0 = qx + qy; s0 = s0 + qz;
    len2 = vu0_sqrt(s0);
    if (len2 < 1e-7f)
        return ok;
    nz = uz / len;
    at = &m->at;
    rx = sx / len2;
    upv = &m->up;
    rz = sz / len2;
    nx = ux / len;
    ny = uy / len;
    ry = sy / len2;

    up->z = nz;
    side.x = rx;
    m1 = rx * nz;
    side.z = rz;
    m2 = nx * rz;
    up->x = nx;
    up->y = ny;
    m3 = rx * ny;
    side.y = ry;
    m4 = nx * ry;
    diff = m2 - m1;
    m6 = ny * rz;
    m5 = ry * nz;
    az = m4 - m3;
    ay = -diff;
    ax = m6 - m5;
    dir_store(direction, ax, ay, az);
    m->at.x = ax;
    tmp.x = ax;
    tmp.y = ay;
    tmp.z = az;
    at->y = direction->y;
    at->z = direction->z;
    m->up.x = up->x;
    upv->y = up->y;
    upv->z = up->z;
    fr0 = side.x;
    fr1 = side.y;
    fr2 = side.z;
    fr0 = -fr0; fr1 = -fr1; fr2 = -fr2;
    m->right.x = fr0;
    m->right.y = fr1;
    m->right.z = fr2;
    tmp.x = fr0;
    tmp.y = fr1;
    tmp.z = fr2;
    return 1;
}
