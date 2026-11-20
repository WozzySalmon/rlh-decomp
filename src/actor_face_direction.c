/* actor_face_direction 0x18c268: UNCHECKED (match_check.py: NO MATCH, 76 words differ, ours 106 words, original
 * 112; without the three float pins the direction's components take other float registers from the first
 * instruction (one up from the original's), and the stores' order changes (6 words shorter; the pattern of
 * actor_matrix_look_along); 2026-11-20: was a forced match, its 16 register pins and eleven empty asms dropped by
 * the owner's rule of 2026-11-19). The forced match's notes: the empty memory fences and the target order of the
 * six stores, six products and three subtractions fix the early block.
 * Builds an orientation from a facing `direction` and an `up` axis (the vector read
 * first, which is normalised in place and becomes out->up): side = direction x up; fills out: right = -side, up =
 * the normalised up, at = up x side; *direction gets the same vector as out->at. Returns 0 (nothing written) when
/* The remaining empty memory fences keep the stores, products and subtractions in the original's order. */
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
    float a;
    float b;
    float c;
    float d;
    float e;
    float f;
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

    ux = up->x; uy = up->y;
    uz = up->z;
    t0 = ux * ux; t1 = uy * uy; t2 = uz * uz;
    len = vu0_sqrt(t0 + t1 + t2);
    if (len < 1e-7f)
        return ok;
    pz = direction->z; py = direction->y; px = direction->x;
    a = pz * ux; b = py * uz; c = px * uz; d = pz * uy; e = px * uy; f = py * ux;
    sy = a - c; sx = b - d; sz = e - f;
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
    fr2 = direction->y;
    tmp.z = az;
    tmp.y = ay;
    at->y = fr2;
    fr0 = direction->z;
    at->z = fr0;
    fr1 = up->x;
    m->up.x = fr1;
    fr0 = up->y;
    upv->y = fr0;
    fr1 = up->z;
    upv->z = fr1;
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
