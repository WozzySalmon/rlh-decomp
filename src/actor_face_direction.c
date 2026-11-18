/* actor_face_direction 0x18c268: byte for byte the original's (match_check.py: MATCH, 2026-11-17, the empty memory
 * fences and the target order of the six stores, six products and three subtractions fix the early block).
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
    register float pz asm("$f0"); /* nudge */
    register float py asm("$f2"); /* nudge */
    float px;
    register float a asm("$f5"); /* nudge */
    float b;
    float c;
    register float d asm("$f0"); /* nudge */
    float e;
    register float f asm("$f2"); /* nudge */
    float sx;
    float sy;
    register float sz asm("$f5"); /* nudge */
    float qy;
    register float qx asm("$f0"); /* nudge */
    float qz;
    float s0;
    float rx;
    register float ry asm("$f3"); /* nudge */
    register float rz asm("$f5"); /* nudge */
    float nx;
    float ny;
    float nz;
    float ax;
    float ay;
    float az;
    register float m1 asm("$f7"); /* nudge: product rx*nz */
    float m2;
    float m3;
    float m4;
    float m5;
    register float m6 asm("$f0"); /* nudge: product ny*rz */
    float diff;
    float fr0;
    register float fr1 asm("$f1"); /* nudge */
    register float fr2 asm("$f2"); /* nudge */


    register float len2 asm("$f3"); /* nudge */
    register RwMatrix *m asm("$7") = out; /* nudge */
    RwV3d *at;
    register RwV3d *upv asm("$4"); /* nudge */
    int ok = 0;
    RwV3d side, tmp;

    ux = up->x; uy = up->y;
    asm volatile("" : "=r"(at), "=r"(out)); /* nudge: pin at row, retire out */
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
    asm volatile("" : : "r"(upv) : "memory"); /* nudge */
    rz = sz / len2;
    asm volatile("" : : "r"(1)); /* nudge: materialise 1 early */
    asm volatile("" : "=f"(nx)); /* nudge */
    nx = ux / len;
    asm volatile("" : "=f"(ny)); /* nudge */
    ny = uy / len;
    ry = sy / len2;

    asm volatile("" ::: "memory"); /* nudge */
    up->z = nz;
    side.x = rx;
    asm volatile("" ::: "memory"); /* nudge: fence */
    m1 = rx * nz;
    side.z = rz;
    m2 = nx * rz;
    up->x = nx;
    asm volatile("" ::: "memory"); /* nudge: fence */
    up->y = ny;
    m3 = rx * ny;
    side.y = ry;
    asm volatile("" ::: "memory"); /* nudge: fence */
    m4 = nx * ry;
    asm volatile("" ::: "memory"); /* nudge: fence */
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
    asm volatile("" ::: "memory"); /* nudge: reload side */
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
