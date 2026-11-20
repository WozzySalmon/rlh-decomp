/* collision_sphere_triangle_cb 0x1a6b00: UNCHECKED (match_check.py: NO MATCH, 234 words differ, ours 263 words,
 * original 264; without the pins the corner pointers swap t2 and t3 and the corner floats take other registers;
 * the reads of a that volatile casts held in order are scheduled differently; 2026-11-20: was a forced match, its
 * 19 register pins, 115 empty asms and three volatile casts dropped by the owner's rule of 2026-11-19).
 * The forced match's notes: staged
 * each cross product with pinned float registers and fences, and moved the ab reloads into the negation branch.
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
    register RwV3d *p2 = &f.corner[2].v;
    RwV3d *p1 = &f.corner[1].v;
    RwV3d *pn = &f.normal.v;
    RwV3d *e0 = &f.edge_normal[0].v, *e1 = &f.edge_normal[1].v, *e2 = &f.edge_normal[2].v;
    int i, lim;
    float t, len;
    /* Scratch values for the normal's length and its inverse. */
    register float ny2;
    register float zz;
    register float nz2;
    register float xx;
    register float x2;
    register float sum;
    register float inv;
    register float yy;
    register float zz2;
    /* Pins keep the first cross's operands and products in the original's registers. */
    float c0x;
    float c0y;
    register float c0z;
    register float n0x;
    register float q1;
    register float q2;
    register float q3;
    float q4;
    register float q5;
    float q6;
    register float zload;
    float zero;
    /* The test call's first two arguments are prepared before the second edge. */
    void *call_arg0;
    void *call_arg1;
    /* Pins keep the first edge's dot product operands in the original's registers. */
    register float cz;
    float cx;
    register float by;
    float bz;
    /* Pins keep the edge vectors' long-lived components in the original's registers. */
    register float abx;
    float cay;
    float caz;
    register float bcx;
    /* Scratch products for the three edge crosses. */
    register float pr1;
    register float pr2;
    register float pr3;
    register float pr4;
    float pr5;
    float pr6;
    /* The second corner's x stays in its own float register. */
    float bx;
    /* The first corner's components and the normal stay in these registers. */
    register float ax;
    register float bcy;
    register float bcz;
    register float p1z;
    register float p1y;
    register float ny;
    register float nz;
    float nx;
    float aby;
    register float abz;
    register float cax;
    float ay;
    float az;

    for (i = 2; i != -1; i--) { do { } while (0); }
    lim = 2;
again:
    lim--;
    if (lim != -1) goto again;

    ax = *(float *)&a->x; dir.x = ax;
    ay = *(float *)&a->y; dir.y = ay;
    az = *(float *)&a->z; dir.z = az;
    f.corner[0].v.x = dir.x; f.corner[0].v.z = dir.z; f.corner[0].v.y = dir.y;
    bx = b->x; dir.x = bx;  abx = bx - ax; 
    by = b->y; dir.y = by; 
    bz = b->z;
    f.corner[1].v.x = dir.x; 
    dir.z = bz; 
    f.corner[1].v.y = dir.y;  f.corner[1].v.z = dir.z;

    cx = c->x; dir.x = cx; 
    cax = ax - cx;  bcx = cx - bx; 
    dir.y = c->y; 
    cz = c->z; 
    f.corner[2].v.y = dir.y; 
    f.corner[2].v.z = cz; 
    dir.z = cz; 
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
    bcz = p2->z; 
    ny = pr3 - pr2; 
    p1z = p1->z; 
    bcy = p2->y; 
    nz = pr4 - pr1; 
    p1y = p1->y; 
    nx = pr6 - pr5; 
    ny = -ny; 
    bc.x = bcx; 
    bcz = bcz - p1z; 
    tmp.z = nz; 
    bcy = bcy - p1y; 
    f.normal.v.x = nx; 
    tmp.y = ny; 
    bc.z = bcz; 
    bc.y = bcy; 
    ny2 = ny * ny; 
    tmp.x = nx; 
    pn->y = ny; 
    zz = tmp.z; 
    pn->z = zz; 
    nz2 = zz * zz; 
    xx = f.normal.v.x; 
    x2 = xx * xx; 
    sum = x2 + ny2 + nz2;

    len = vu0_sqrt(sum);
    zero = 0.0f;
    inv = 1.0f / len;
    xx = f.normal.v.x * inv;
    f.normal.v.x = xx;
    yy = pn->y; zz2 = pn->z;
    yy = yy * inv; zz2 = zz2 * inv;
    pn->y = yy; pn->z = zz2;

    c0z = ca.z; n0x = f.normal.v.x; c0x = ca.x; 
    q1 = yy * c0z; 
    c0y = ca.y; 
    q2 = n0x * c0z; 
    q3 = c0x * zz2; 
    q4 = n0x * c0y; 
    q5 = c0x * yy; 
    q2 = q2 - q3; 
    q6 = c0y * zz2; 
    q4 = q4 - q5; 
    q2 = -q2; 
    q1 = q1 - q6; 
    tmp.z = q4; 
    tmp.y = q2; 
    f.edge_normal[0].v.x = q1; 
    tmp.x = q1; 
    e0->y = q2; 
    zload = tmp.z; e0->z = zload;
    q6 = f.edge_normal[0].v.x; ny2 = ab.x; q6 = q6 * ny2;
    q3 = ab.y; 
    q1 = ab.z; 
    if (q6 + e0->y * q3 + e0->z * q1 < zero) {
        q6 = f.normal.v.x; zload = pn->y; q2 = pn->z; 
        zload = -zload; q2 = -q2; q6 = -q6; 
        tmp.y = zload; 
        tmp.z = q2; 
        tmp.x = q6; 
        f.normal.v.x = q6; pn->y = zload; 
        q6 = tmp.z; pn->z = q6; 
        zload = e0->y; 
        q2 = e0->z; 
        q6 = f.edge_normal[0].v.x; 
        zload = -zload; q2 = -q2; q6 = -q6; 
        tmp.y = zload; 
        tmp.z = q2; 
        f.edge_normal[0].v.x = q6; 
        tmp.x = q6; 
        e0->y = zload; 
        e0->z = tmp.z;
        ny2 = ab.x; 
        q3 = ab.y; 
        q1 = ab.z; 
    }

    q4 = pn->z; 
    call_arg0 = &f; 
    q2 = f.normal.v.x; 
    call_arg1 = push; 
    q6 = pn->y; 
    zz2 = ny2 * q4; 
    zload = q2 * q1; 
    ny2 = ny2 * q6; 
    q4 = q3 * q4; 
    q2 = q2 * q3; 
    zload = zload - zz2; 
    q6 = q6 * q1; 
    q2 = q2 - ny2; 
    zload = -zload; 
    q6 = q6 - q4; 
    tmp.z = q2; 
    tmp.y = zload; 
    tmp.x = q6; 
    f.edge_normal[1].v.x = q6; 
    e1->y = zload; 
    e1->z = tmp.z;

    q3 = pn->z; q1 = bc.z; c0x = f.normal.v.x; 
    n0x = bc.x; 
    c0y = pn->y; 
    ny2 = c0x * q1; 
    zz = bc.y; 
    zz2 = n0x * q3; 
    n0x = n0x * c0y; 
    c0x = c0x * zz; 
    ny2 = ny2 - zz2; 
    c0y = c0y * q1; 
    zz = zz * q3; 
    ny2 = -ny2; 
    c0x = c0x - n0x; 
    c0y = c0y - zz; 
    tmp.y = ny2; 
    tmp.z = c0x; 
    f.edge_normal[2].v.x = c0y; 
    tmp.x = c0y; 
    e2->y = ny2; 
    e2->z = tmp.z;

    if (collision_triangle_sphere_test(call_arg0, call_arg1, &dir, &t) == 1) {
        ca.x = t * dir.x; ca.y = t * dir.y; ca.z = t * dir.z;
        push->centre.x = push->centre.x + ca.x;
        push->centre.y = push->centre.y + ca.y;
        push->centre.z = push->centre.z + ca.z;
    }
    return triangle;
}

