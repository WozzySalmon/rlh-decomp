/* collision_sphere_triangle_cb 0x1a6b00: the world-intersect callback of collision_sphere_world. Builds the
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
    RwV3d ab, ca, bc;
    RwV3d *a = tri->vertex[0], *b = tri->vertex[1], *c = tri->vertex[2];
    float t, inv, len;

    f.corner[0].v = *a;
    f.corner[1].v = *b;
    f.corner[2].v = *c;
    dir = *c;
    ab.x = b->x - a->x; ab.y = b->y - a->y; ab.z = b->z - a->z;
    ca.x = a->x - c->x; ca.y = a->y - c->y; ca.z = a->z - c->z;
    bc.x = c->x - b->x; bc.y = c->y - b->y; bc.z = c->z - b->z;
    f.normal.v.x = ca.y * ab.z - ab.y * ca.z;
    f.normal.v.y = -(ca.x * ab.z - ab.x * ca.z);
    f.normal.v.z = ca.x * ab.y - ab.x * ca.y;
    len = vu0_sqrt(f.normal.v.x * f.normal.v.x + f.normal.v.y * f.normal.v.y + f.normal.v.z * f.normal.v.z);
    inv = 1.0f / len;
    f.normal.v.x = f.normal.v.x * inv;
    f.normal.v.y = f.normal.v.y * inv;
    f.normal.v.z = f.normal.v.z * inv;
    f.edge_normal[0].v.x = f.normal.v.y * ca.z - ca.y * f.normal.v.z;
    f.edge_normal[0].v.y = -(f.normal.v.x * ca.z - ca.x * f.normal.v.z);
    f.edge_normal[0].v.z = f.normal.v.x * ca.y - ca.x * f.normal.v.y;
    if (f.edge_normal[0].v.x * ab.x + f.edge_normal[0].v.y * ab.y + f.edge_normal[0].v.z * ab.z < 0.0f) {
        f.normal.v.x = -f.normal.v.x; f.normal.v.y = -f.normal.v.y; f.normal.v.z = -f.normal.v.z;
        f.edge_normal[0].v.x = -f.edge_normal[0].v.x; f.edge_normal[0].v.y = -f.edge_normal[0].v.y; f.edge_normal[0].v.z = -f.edge_normal[0].v.z;
    }
    f.edge_normal[1].v.x = f.normal.v.y * ab.z - ab.y * f.normal.v.z;
    f.edge_normal[1].v.y = -(f.normal.v.x * ab.z - ab.x * f.normal.v.z);
    f.edge_normal[1].v.z = f.normal.v.x * ab.y - ab.x * f.normal.v.y;
    f.edge_normal[2].v.x = f.normal.v.y * bc.z - bc.y * f.normal.v.z;
    f.edge_normal[2].v.y = -(f.normal.v.x * bc.z - bc.x * f.normal.v.z);
    f.edge_normal[2].v.z = f.normal.v.x * bc.y - bc.x * f.normal.v.y;
    if (collision_triangle_sphere_test(&f, push, &dir, &t) == 1) {
        push->centre.x = push->centre.x + t * dir.x;
        push->centre.y = push->centre.y + t * dir.y;
        push->centre.z = push->centre.z + t * dir.z;
    }
    return triangle;
}
