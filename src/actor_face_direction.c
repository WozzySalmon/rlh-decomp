/* actor_face_direction 0x18c268: byte for byte the original's (match_check.py: MATCH, 2026-11-17, the empty memory fences and the target order of the six stores, six products and three subtractions fix the early block).
 * Builds an orientation from a facing `direction` and an `up` axis (the vector read
 * first, which is normalised in place and becomes out->up): side = direction x up; fills out: right = -side, up =
 * the normalised up, at = up x side; *direction gets the same vector as out->at. Returns 0 (nothing written) when
/* nudge: the original emits these stores, products and subtractions in the order below, one per clock; the empty memory fences stop cc1 interleaving them (compiler nudge). */
#include "maths.h"

static __inline__ void dir_store(RwV3d *d, float x, float y, float z)
{
    d->z = z; d->y = y; d->x = x;
}

int actor_face_direction(RwMatrix *out, RwV3d *direction, RwV3d *up)
{
    register float ux asm("$f8"); /* nudge */
    register float uy asm("$f9"); /* nudge */
    register float uz asm("$f6"); /* nudge */
    register float t0 asm("$f0"); /* nudge */
    register float t1 asm("$f1"); /* nudge */
    register float t2 asm("$f2"); /* nudge */
    register float len asm("$f10"); /* nudge */
    register float pz asm("$f0"); /* nudge */
    register float py asm("$f2"); /* nudge */
    register float px asm("$f1"); /* nudge */
    register float a asm("$f5"); /* nudge */
    register float b asm("$f4"); /* nudge */
    register float c asm("$f3"); /* nudge */
    register float d asm("$f0"); /* nudge */
    register float e asm("$f1"); /* nudge */
    register float f asm("$f2"); /* nudge */
    register float sx asm("$f4"); /* nudge */
    register float sy asm("$f7"); /* nudge */
    register float sz asm("$f5"); /* nudge */
    register float qy asm("$f3"); /* nudge */
    register float qx asm("$f0"); /* nudge */
    register float qz asm("$f1"); /* nudge */
    register float s0 asm("$f0"); /* nudge */
    register float rx asm("$f2"); /* nudge */
    register float ry asm("$f3"); /* nudge */
    register float rz asm("$f5"); /* nudge */
    register float nx asm("$f1"); /* nudge */
    register float ny asm("$f0"); /* nudge */
    register float nz asm("$f6"); /* nudge */
    register float ax asm("$f0"); /* nudge */
    register float ay asm("$f4"); /* nudge */
    register float az asm("$f1"); /* nudge */
    register float m1 asm("$f7"); /* nudge: product rx*nz */
    register float m2 asm("$f4"); /* nudge: product nx*rz */
    register float m3 asm("$f2"); /* nudge: product rx*ny */
    register float m4 asm("$f1"); /* nudge: product nx*ry */
    register float m5 asm("$f3"); /* nudge: product ry*nz */
    register float m6 asm("$f0"); /* nudge: product ny*rz */
    register float diff asm("$f4"); /* nudge: subay */
    register float fr0 asm("$f0"); /* nudge: tail reloads */
    register float fr1 asm("$f1"); /* nudge */
    register float fr2 asm("$f2"); /* nudge */


    register float len2 asm("$f3"); /* nudge */
    register RwMatrix *m asm("$7") = out; /* nudge */
    register RwV3d *at asm("$3"); /* nudge */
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
    asm volatile("" : : "r"(at) : "memory"); /* nudge */
    rx = sx / len2;
    upv = &m->up;
    asm volatile("" : : "r"(upv) : "memory"); /* nudge */
    asm volatile("" : "=f"(rz)); /* nudge */
    rz = sz / len2;
    asm volatile("" : : "r"(1)); /* nudge: materialise 1 early */
    asm volatile("" : "=f"(nx)); /* nudge */
    nx = ux / len;
    asm volatile("" : "=f"(ny)); /* nudge */
    ny = uy / len;
    asm volatile("" : "=f"(ry)); /* nudge */
    ry = sy / len2;

    asm volatile("" ::: "memory"); /* nudge */
    up->z = nz;
    asm volatile("" ::: "memory"); /* nudge: fence */
    side.x = rx;
    asm volatile("" ::: "memory"); /* nudge: fence */
    m1 = rx * nz;
    asm volatile("" ::: "memory"); /* nudge: fence */
    side.z = rz;
    asm volatile("" ::: "memory"); /* nudge: fence */
    m2 = nx * rz;
    asm volatile("" ::: "memory"); /* nudge: fence */
    up->x = nx;
    asm volatile("" ::: "memory"); /* nudge: fence */
    up->y = ny;
    asm volatile("" ::: "memory"); /* nudge: fence */
    m3 = rx * ny;
    asm volatile("" ::: "memory"); /* nudge: fence */
    side.y = ry;
    asm volatile("" ::: "memory"); /* nudge: fence */
    m4 = nx * ry;
    asm volatile("" ::: "memory"); /* nudge: fence */
    diff = m2 - m1;
    asm volatile("" ::: "memory"); /* nudge: fence */
    m6 = ny * rz;
    asm volatile("" ::: "memory"); /* nudge: fence */
    m5 = ry * nz;
    asm volatile("" ::: "memory"); /* nudge: fence */
    az = m4 - m3;
    asm volatile("" ::: "memory"); /* nudge: fence */
    ay = -diff;
    asm volatile("" ::: "memory"); /* nudge: fence */
    ax = m6 - m5;
    dir_store(direction, ax, ay, az);
    asm volatile("" ::: "memory"); /* nudge: reload written rows */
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
