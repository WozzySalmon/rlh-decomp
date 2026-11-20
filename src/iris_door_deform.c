/* iris_door_deform 0x1b5538: UNCHECKED (match_check.py: NO MATCH, 4 words differ, ours 249 words, original 249;
 * two vector components are stored to and reloaded from fixed stack slots where the original reaches them through
 * a pointer in v1; 2026-11-20: was a forced match, its empty asm dropped by the owner's rule of 2026-11-19). The
 * forced match's notes: the 0.0 clamp is an if/else if that keeps the third clamp off the negative case's path,
 * and the normalize's slot is an inline that holds its address in a register.
 * Reshapes an iris door's mesh (rings 0 to 4 of its 6 rings of 30 points are moved; vertices 180-359, the other
 * face, copy 0-179) for its opening, but only when the opening differs from the one last drawn (by 1e-6 or more).
 * Ring k (0 to 4) has the radius r x (o + (1 - o) k / 4) with o the opening held to 0..0.99 (the aperture closes
 * to a small hole, never to nothing), its points in the door plane at the blade directions, and the odd rings
 * pushed out of the plane (vertex x) by (r / 10) o (k / 4)^2. Then the normals are rebuilt: cleared, each of the
 * first 600 triangles adds its (unnormalised) face normal to its three vertices, and each is normalised on VU0
 * (vrsqrt, not guarded against zero). The geometry is locked with flags 6 around the edit (verified; the lock
 * flags' meaning inferred). */
#include "iris_door.h"
#include "model.h"
#include "camera_actor.h"
#include "renderware.h"
#include "system.h"
#include "spline.h"   /* fpu_abs */

#define IRIS_RINGS 5
#define IRIS_VERTICES 360    /* the mesh: 6 rings of 30 on each of two faces; the outermost ring (vertices
                                150-179) is never moved (verified) */
#define IRIS_TRIANGLES 600   /* fixed in the original, not the geometry's count (verified) */

/* camera_vu0_normalize's instructions (verified: this function's own copy keeps no w) on a copy of `vec` in a
 * 12-byte slot. Written as an inline with two views of the slot, as the original's code has them: x is reached off
 * the stack, y and z through the slot's address held in a register, in both directions. */
static __inline__ void unit_vector(RwV3d *vec, RwV3d *slot)
{
    RwV3d *t = slot;

    /* nudge: keeps the slot's address in a register, which is how the original reaches y and z; without it they
     * become 36(sp) and 40(sp) instead of 4(v1) and 8(v1) (4 words differ). */
    slot->x = vec->x;
    t->y = vec->y;
    t->z = vec->z;
    __asm__ __volatile__(
        "lqc2 $vf5, 0(%0)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vrsqrt Q, $vf0w, $vf4x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf5, $vf5, Q\n\t"
        "vnop\n\t"
        "sqc2 $vf5, 0(%0)\n\t"
        : : "r"(t) : "memory");
    vec->x = slot->x;
    vec->y = t->y;
    vec->z = t->z;
}

void iris_door_deform(IrisDoorDeform *deform, void *clump)
{
    void *geometry;
    void *geo;
    int vertex_count, triangle_count;
    RwV3d *vertices, *normals;
    unsigned short (*triangles)[4];
    float open, r10;
    int i, n;
    RwV3d face;
    RwV3d unit;

    float before = deform->opening;
    float diff = deform->opening_drawn - before;

    if (dpcmp(fptodp(__builtin_fabsf(diff)), 1e-6) < 0)
        return;
    model_mesh_arrays(clump, &geometry, &vertex_count, (void **)&vertices, (void **)&normals,
                      &triangle_count, (void **)&triangles, 0, 0, 0);
    RpGeometryLock(geometry, 6);

    n = 0;
    open = deform->opening;
    r10 = deform->radius / 10.0f;
    if (0.99f < open)
        open = 0.99f;
    if (open < 0.0f)
        open = 0.0f;
    else if (1.0f < open)
        open = 1.0f;
    i = 0;
    for (; i < IRIS_RINGS; i++) {
        float share = (float)i * 0.25f;
        float radius = deform->radius * (open + (1.0f - open) * share);
        float lift = (i & 1) ? r10 * open * share * share : 0.0f;
        float *blade = (float *)deform;
        int j;

        for (j = 0; j < IRIS_RING_POINTS; n++, j++, blade += 4) {
            vertices[n].x = lift;
            vertices[n].y = blade[9] * radius;
            vertices[n].z = blade[10] * radius;
        }
    }
    for (i = 0; i < IRIS_VERTICES / 2; i++) {
        int k = i + IRIS_VERTICES / 2;

        vertices[k] = vertices[i];
    }
    memset(normals, 0, IRIS_VERTICES * sizeof(RwV3d));
    geo = geometry;
    for (i = 0; i < IRIS_TRIANGLES; i++) {
        int i0 = triangles[i][0];
        int i1 = triangles[i][1];
        int i2 = triangles[i][2];
        float e1x = vertices[i1].x - vertices[i0].x;
        float e1y = vertices[i1].y - vertices[i0].y;
        float e1z = vertices[i1].z - vertices[i0].z;
        float e2x = vertices[i2].x - vertices[i0].x;
        float e2y = vertices[i2].y - vertices[i0].y;
        float e2z = vertices[i2].z - vertices[i0].z;

        face.x = e1y * e2z - e2y * e1z;
        face.y = e1z * e2x - e2z * e1x;
        face.z = e1x * e2y - e2x * e1y;
        normals[i0].x += face.x;
        normals[i0].y += face.y;
        normals[i0].z += face.z;
        normals[i1].x += face.x;
        normals[i1].y += face.y;
        normals[i1].z += face.z;
        normals[i2].x += face.x;
        normals[i2].y += face.y;
        normals[i2].z += face.z;
    }
    {
        RwV3d *v = normals;

        for (i = 0; i < IRIS_VERTICES; i++)
            unit_vector(&v[i], &unit);
    }
    RpGeometryUnlock(geo);
}
