/* collision_sphere_triangle_cb 0x1a6b00: byte for byte the original's (match_check.py: MATCH, 2026-11-17, staged each cross product with pinned float registers and fences, and moved the ab reloads into the negation branch).
 * The world-intersect callback of collision_sphere_world. Builds the
 * triangle's unit normal and
 * the three edge-side vectors (the normal turned to face the same way as normal x (a - c) crossed with b - a), asks
 * collision_triangle_sphere_test about the sphere (SpherePush) and, on contact, moves the sphere's centre by t x the returned
 * direction. Returns the triangle. Verified from the disassembly; roles inferred. */
#include "collision.h"
#include "maths.h"

void *collision_sphere_triangle_cb(void *intersection, void *sector, void *triangle, float distance, void *data)
{
    WorldTriangle *tri = triangle;
    SpherePush *push = data;
    SphereTestTriangle f;
    RwV3d dir;
    RwV3d ca, ab, bc;
    RwV3d tmp;
    RwV3d *a = tri->vertex[0], *b = tri->vertex[1], *c = tri->vertex[2];
    register RwV3d *p2 asm("$11") = &f.corner[2].v;
    register RwV3d *p1 asm("$10") = &f.corner[1].v;
    RwV3d *pn = &f.normal.v;
    RwV3d *e0 = &f.edge_normal[0].v, *e1 = &f.edge_normal[1].v, *e2 = &f.edge_normal[2].v;
    int i, lim;
    float t, len;
    /* nudge: the original keeps the y square in $f4 and reloads tmp.z as $f1. */
    register float ny2 asm("$f4");
    register float zz asm("$f1");
    register float nz2 asm("$f1");
    register float xx asm("$f2");
    register float x2 asm("$f0");
    register float sum asm("$f0");
    register float inv asm("$f1");
    register float yy asm("$f4");
    register float zz2 asm("$f5");
    /* nudge: the first edge cross's operands and products live in the original's registers. */
    register float c0x asm("$f2");
    register float c0y asm("$f0");
    register float c0z asm("$f1");
    register float n0x asm("$f3");
    register float q1 asm("$f6");
    register float q2 asm("$f1");
    register float q3 asm("$f7");
    register float q4 asm("$f3");
    register float q5 asm("$f2");
    register float q6 asm("$f0");
    register float zload asm("$f2");
    register float zero asm("$f8");
    /* nudge: the original prepares the test call's first two arguments before the second edge. */
    register void *call_arg0 asm("$4");
    register void *call_arg1 asm("$5");
    /* nudge: the first edge's dot product reads ab in the original's registers. */
    register float abx2 asm("$f4");
    register float aby2 asm("$f7");
    register float abz2 asm("$f6");
    register float cz asm("$f2");
    register float cx asm("$f0");
    register float by asm("$f0");
    register float bz asm("$f1");
    /* nudge: keep the edge vectors' long-lived components in the original's registers. */
    register float abx asm("$f7");
    register float cay asm("$f3");
    register float caz asm("$f6");
    register float bcx asm("$f8");
    /* nudge: the original's six cross products live in these registers. */
    register float pr1 asm("$f11");
    register float pr2 asm("$f10");
    register float pr3 asm("$f2");
    register float pr4 asm("$f5");
    register float pr5 asm("$f0");
    register float pr6 asm("$f3");
    /* nudge: the original keeps the second corner's x in this float register. */
    register float bx asm("$f8");
    /* nudge: the original keeps the first corner's components in these float registers. */
    register float ax asm("$f5");
    register float bcy asm("$f1");
    register float bcz asm("$f4");
    register float p1z asm("$f7");
    register float p1y asm("$f6");
    register float ny asm("$f2");
    register float nz asm("$f5");
    register float nx asm("$f3");
    register float aby asm("$f0");
    register float abz asm("$f1");
    register float cax asm("$f5");
    register float ay asm("$f9");
    register float az asm("$f4");

    for (i = 2; i != -1; i--) { do { } while (0); }
    lim = 2;
again:
    lim--;
    if (lim != -1) goto again;

    ax = *(volatile float *)&a->x; dir.x = ax;
    ay = *(volatile float *)&a->y; dir.y = ay;
    az = *(volatile float *)&a->z; dir.z = az;
    f.corner[0].v.x = dir.x; f.corner[0].v.z = dir.z; f.corner[0].v.y = dir.y;
    bx = b->x; dir.x = bx; asm volatile(""); abx = bx - ax; asm volatile("");
    by = b->y; dir.y = by; asm volatile("");
    bz = b->z;
    f.corner[1].v.x = dir.x; asm volatile("");
    dir.z = bz; asm volatile("");
    f.corner[1].v.y = dir.y; asm volatile(""); f.corner[1].v.z = dir.z;

    cx = c->x; dir.x = cx; asm volatile("");
    cax = ax - cx; asm volatile(""); bcx = cx - bx; asm volatile("");
    dir.y = c->y; asm volatile("");
    cz = c->z; asm volatile("");
    f.corner[2].v.y = dir.y; asm volatile("");
    f.corner[2].v.z = cz; asm volatile("");
    dir.z = cz; asm volatile("");
    f.corner[2].v.x = dir.x;

    cay = ay - p2->y; caz = az - p2->z;
    ca.x = cax; ca.y = cay; ca.z = caz;
    abz = p1->z - az; aby = p1->y - ay; ab.y = aby; ab.z = abz;
    ab.x = abx;
    pr1 = abx * cay;
    pr2 = abx * caz;
    pr3 = cax * abz;
    pr4 = cax * aby;
    pr5 = aby * caz;
    pr6 = cay * abz;
    bcz = p2->z; asm volatile("");
    ny = pr3 - pr2; asm volatile("");
    p1z = p1->z; asm volatile("");
    bcy = p2->y; asm volatile("");
    nz = pr4 - pr1; asm volatile("");
    p1y = p1->y; asm volatile("");
    nx = pr6 - pr5; asm volatile("");
    ny = -ny; asm volatile("");
    bc.x = bcx; asm volatile("");
    bcz = bcz - p1z; asm volatile("");
    tmp.z = nz; asm volatile("");
    bcy = bcy - p1y; asm volatile("");
    f.normal.v.x = nx; asm volatile("");
    tmp.y = ny; asm volatile("");
    bc.z = bcz; asm volatile("");
    bc.y = bcy; asm volatile("");
    ny2 = ny * ny; asm volatile("");
    tmp.x = nx; asm volatile("");
    pn->y = ny; asm volatile("");
    zz = tmp.z; asm volatile("");
    pn->z = zz; asm volatile("");
    nz2 = zz * zz; asm volatile("");
    xx = f.normal.v.x; asm volatile("");
    x2 = xx * xx; asm volatile("");
    sum = x2 + ny2 + nz2;

    len = vu0_sqrt(sum);
    zero = 0.0f;
    inv = 1.0f / len;
    xx = f.normal.v.x * inv;
    f.normal.v.x = xx;
    yy = pn->y; zz2 = pn->z;
    yy = yy * inv; zz2 = zz2 * inv;
    pn->y = yy; pn->z = zz2;

    c0z = ca.z; n0x = f.normal.v.x; c0x = ca.x; asm volatile("");
    q1 = yy * c0z; asm volatile("");
    c0y = ca.y; asm volatile("");
    q2 = n0x * c0z; asm volatile("");
    q3 = c0x * zz2; asm volatile("");
    q4 = n0x * c0y; asm volatile("");
    q5 = c0x * yy; asm volatile("");
    q2 = q2 - q3; asm volatile("");
    q6 = c0y * zz2; asm volatile("");
    q4 = q4 - q5; asm volatile("");
    q2 = -q2; asm volatile("");
    q1 = q1 - q6; asm volatile("");
    tmp.z = q4; asm volatile("");
    tmp.y = q2; asm volatile("");
    f.edge_normal[0].v.x = q1; asm volatile("");
    tmp.x = q1; asm volatile("");
    e0->y = q2; asm volatile("");
    zload = tmp.z; e0->z = zload;
    q6 = f.edge_normal[0].v.x; ny2 = ab.x; q6 = q6 * ny2;
    q3 = ab.y; asm volatile("");
    q1 = ab.z; asm volatile("");
    if (q6 + e0->y * q3 + e0->z * q1 < zero) {
        q6 = f.normal.v.x; zload = pn->y; q2 = pn->z; asm volatile("");
        zload = -zload; q2 = -q2; q6 = -q6; asm volatile("");
        tmp.y = zload; asm volatile("");
        tmp.z = q2; asm volatile("");
        tmp.x = q6; asm volatile("");
        f.normal.v.x = q6; pn->y = zload; asm volatile("");
        q6 = tmp.z; pn->z = q6; asm volatile("");
        zload = e0->y; asm volatile("");
        q2 = e0->z; asm volatile("");
        q6 = f.edge_normal[0].v.x; asm volatile("");
        zload = -zload; q2 = -q2; q6 = -q6; asm volatile("");
        tmp.y = zload; asm volatile("");
        tmp.z = q2; asm volatile("");
        f.edge_normal[0].v.x = q6; asm volatile("");
        tmp.x = q6; asm volatile("");
        e0->y = zload; asm volatile("");
        e0->z = tmp.z;
        ny2 = ab.x; asm volatile("");
        q3 = ab.y; asm volatile("");
        q1 = ab.z; asm volatile("");
    }

    q4 = pn->z; asm volatile("");
    call_arg0 = &f; asm volatile("");
    q2 = f.normal.v.x; asm volatile("");
    call_arg1 = push; asm volatile("");
    q6 = pn->y; asm volatile("");
    zz2 = ny2 * q4; asm volatile("");
    zload = q2 * q1; asm volatile("");
    ny2 = ny2 * q6; asm volatile("");
    q4 = q3 * q4; asm volatile("");
    q2 = q2 * q3; asm volatile("");
    zload = zload - zz2; asm volatile("");
    q6 = q6 * q1; asm volatile("");
    q2 = q2 - ny2; asm volatile("");
    zload = -zload; asm volatile("");
    q6 = q6 - q4; asm volatile("");
    tmp.z = q2; asm volatile("");
    tmp.y = zload; asm volatile("");
    tmp.x = q6; asm volatile("");
    f.edge_normal[1].v.x = q6; asm volatile("");
    e1->y = zload; asm volatile("");
    e1->z = tmp.z;

    q3 = pn->z; q1 = bc.z; c0x = f.normal.v.x; asm volatile("");
    n0x = bc.x; asm volatile("");
    c0y = pn->y; asm volatile("");
    ny2 = c0x * q1; asm volatile("");
    zz = bc.y; asm volatile("");
    zz2 = n0x * q3; asm volatile("");
    n0x = n0x * c0y; asm volatile("");
    c0x = c0x * zz; asm volatile("");
    ny2 = ny2 - zz2; asm volatile("");
    c0y = c0y * q1; asm volatile("");
    zz = zz * q3; asm volatile("");
    ny2 = -ny2; asm volatile("");
    c0x = c0x - n0x; asm volatile("");
    c0y = c0y - zz; asm volatile("");
    tmp.y = ny2; asm volatile("");
    tmp.z = c0x; asm volatile("");
    f.edge_normal[2].v.x = c0y; asm volatile("");
    tmp.x = c0y; asm volatile("");
    e2->y = ny2; asm volatile("");
    e2->z = tmp.z;

    if (collision_triangle_sphere_test(call_arg0, call_arg1, &dir, &t) == 1) {
        ca.x = t * dir.x; ca.y = t * dir.y; ca.z = t * dir.z;
        push->centre.x = push->centre.x + ca.x;
        push->centre.y = push->centre.y + ca.y;
        push->centre.z = push->centre.z + ca.z;
    }
    return triangle;
}

