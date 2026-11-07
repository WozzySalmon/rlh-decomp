/* iris_door_deform 0x1b5538: reshapes an iris door's mesh (rings 0 to 4 of its 6 rings of 30 points are moved; vertices 180-359, the other face, copy 0-179) for its opening, but only when the opening differs from the one last drawn (by 1e-6 or more). Ring k (0 to 4) has the radius r x (o + (1 - o) k / 4) with o the opening held to 0..0.99 (the aperture closes to a small hole, never to nothing), its points in the door plane at the blade directions, and the odd rings pushed out of the plane (vertex x) by (r / 10) o (k / 4)^2. Then the normals are rebuilt: cleared, each of the first 600 triangles adds its (unnormalised) face normal to its three vertices, and each is normalised on VU0 (vrsqrt, not guarded against zero). The geometry is locked with flags 6 around the edit (verified; the lock flags' meaning inferred). */
#include "iris_door.h"
#include "model.h"
#include "camera_actor.h"
#include "renderware.h"
#include "system.h"
#include "spline.h"   /* fpu_abs */

#define IRIS_RINGS 5
#define IRIS_VERTICES 360    /* the mesh: 6 rings of 30 on each of two faces; the outermost ring (vertices 150-179) is never moved (verified) */
#define IRIS_TRIANGLES 600   /* fixed in the original, not the geometry's count (verified) */

void iris_door_deform(IrisDoorDeform *deform, void *clump)
{
    void *geometry;
    int vertex_count, triangle_count;
    RwV3d *vertices, *normals;
    unsigned short (*triangles)[4];
    float open, r10;
    int i, ring;

    if (dpcmp(fptodp(fpu_abs(deform->opening_drawn - deform->opening)), 1e-6) < 0)
        return;
    model_mesh_arrays(clump, &geometry, &vertex_count, (void **)&vertices, (void **)&normals,
                      &triangle_count, (void **)&triangles, 0, 0, 0);
    RpGeometryLock(geometry, 6);

    open = deform->opening;
    r10 = deform->radius / 10.0f;
    if (0.99f < open)
        open = 0.99f;
    if (open < 0.0f)
        open = 0.0f;
    if (1.0f < open)
        open = 1.0f;
    for (ring = 0; ring < IRIS_RINGS; ring++) {
        float share = (float)ring * 0.25f;
        float radius = deform->radius * (open + (1.0f - open) * share);
        float lift = (ring & 1) ? r10 * open * share * share : 0.0f;
        int j;

        for (j = 0; j < IRIS_RING_POINTS; j++) {
            RwV3d *v = &vertices[ring * IRIS_RING_POINTS + j];

            v->x = lift;
            v->y = deform->blades[j].y * radius;
            v->z = deform->blades[j].z * radius;
        }
    }
    for (i = 0; i < IRIS_VERTICES / 2; i++)
        vertices[i + IRIS_VERTICES / 2] = vertices[i];
    memset(normals, 0, IRIS_VERTICES * sizeof(RwV3d));
    for (i = 0; i < IRIS_TRIANGLES; i++) {
        RwV3d *a = &vertices[triangles[i][0]];
        RwV3d *b = &vertices[triangles[i][1]];
        RwV3d *c = &vertices[triangles[i][2]];
        float e1x = b->x - a->x, e1y = b->y - a->y, e1z = b->z - a->z;
        float e2x = c->x - a->x, e2y = c->y - a->y, e2z = c->z - a->z;
        RwV3d n;

        n.x = e1y * e2z - e2y * e1z;
        n.y = e1z * e2x - e2z * e1x;
        n.z = e1x * e2y - e2x * e1y;
        normals[triangles[i][0]].x += n.x;
        normals[triangles[i][0]].y += n.y;
        normals[triangles[i][0]].z += n.z;
        normals[triangles[i][1]].x += n.x;
        normals[triangles[i][1]].y += n.y;
        normals[triangles[i][1]].z += n.z;
        normals[triangles[i][2]].x += n.x;
        normals[triangles[i][2]].y += n.y;
        normals[triangles[i][2]].z += n.z;
    }
    for (i = 0; i < IRIS_VERTICES; i++)
        camera_vu0_normalize(&normals[i]);
    RpGeometryUnlock(geometry);
}
