/* collision_sphere_triangle_cb 0x1a6b00: byte for byte the original's (match_check.py: MATCH).
 * The world-intersect callback of collision_sphere_world. Builds the triangle's unit normal and the three
 * edge-side vectors (the normal turned to face the same way as normal x (a - c) crossed with b - a), asks
 * collision_triangle_sphere_test about the sphere (SpherePush) and, on contact, moves the sphere's centre by t x
 * the returned direction. Returns the triangle. Verified from the disassembly; roles inferred. */
#include "collision.h"
#include "maths.h"

static __inline__ void vec3_cross(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    float x = a->y * b->z - b->y * a->z;
    float y = -(a->x * b->z - b->x * a->z);
    float z = a->x * b->y - b->x * a->y;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

void *collision_sphere_triangle_cb(void *intersection, void *sector, void *triangle, float distance, void *data)
{
    WorldTriangle *tri = triangle;
    SpherePush *push = data;
    SphereTestTriangle f;
    RwV3d dir;
    RwV3d ca, ab, bc;
    RwV3d tmp;
    float t, len, inv;
    int i, lim;
    RwV3d *a, *b, *c;
    RwV3d *p1, *p2, *pn, *e0, *e1, *e2;

    /* nudge: the two empty loops stand in for the C++ array constructors of f.corner and f.edge_normal. */
    for (i = 2; i != -1; i--) { DEBUG_STUB(); }
    lim = 2;
again:
    lim--;
    if (lim != -1) goto again;

    a = tri->vertex[0];
    b = tri->vertex[1];
    c = tri->vertex[2];
    /* nudge: assigning member pointers after the loops lets CSE fold .x to sp+off while keeping .y/.z on tN. */
    p2 = &f.corner[2].v;
    p1 = &f.corner[1].v;
    pn = &f.normal.v;
    e0 = &f.edge_normal[0].v;
    e1 = &f.edge_normal[1].v;
    e2 = &f.edge_normal[2].v;

    copy_vec3(&dir, a);
    copy_vec3(&f.corner[0].v, &dir);
    copy_vec3(&dir, b);
    copy_vec3(&f.corner[1].v, &dir);
    copy_vec3(&dir, c);
    copy_vec3(&f.corner[2].v, &dir);

    sub_vec3(&ca, &f.corner[0].v, p2);
    sub_vec3(&ab, p1, &f.corner[0].v);
    sub_vec3(&bc, p2, p1);

    vec3_cross(&tmp, &ca, &ab);
    copy_vec3(pn, &tmp);

    len = vu0_sqrt(dot_vec3(pn, pn));
    inv = 1.0f / len;
    pn->x = pn->x * inv;
    pn->y = pn->y * inv;
    pn->z = pn->z * inv;

    vec3_cross(&tmp, pn, &ca);
    copy_vec3(e0, &tmp);

    if (dot_vec3(e0, &ab) < 0.0f) {
        neg_vec3(&tmp, pn);
        copy_vec3(pn, &tmp);
        neg_vec3(&tmp, e0);
        copy_vec3(e0, &tmp);
    }

    vec3_cross(&tmp, pn, &ab);
    copy_vec3(e1, &tmp);

    vec3_cross(&tmp, pn, &bc);
    copy_vec3(e2, &tmp);

    if (collision_triangle_sphere_test(&f, push, &dir, &t) == 1) {
        ca.x = t * dir.x;
        ca.y = t * dir.y;
        ca.z = t * dir.z;
        push->centre.x = push->centre.x + ca.x;
        push->centre.y = push->centre.y + ca.y;
        push->centre.z = push->centre.z + ca.z;
    }
    return triangle;
}
