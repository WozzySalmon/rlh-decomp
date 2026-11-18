/* bsp_build_from_geometry 0x188448: the per-mesh callback bsp_build_for_atomic hands RenderWare's for-all-meshes
 * walk: for each triangle of the geometry it builds a polygon record (the mesh's material, the three corners with
 * their position, packed normal, colour and texture coordinate) and inserts it into the plane tree. A strip, when
 * bit 0 of the sector owner's flags is set, steps its three indices by one; otherwise the mesh is a list and they
 * step by three. The face normal is the cross product of the first corner's two edges, the plane's offset the mean
 * of the three corners' distances along it. Returns the mesh (verified from the words; the flag's and the arrays'
 * roles inferred).
 * The replays reach only the early return (the name test), so swap_check.py proves the first 23 instructions and the
 * two loops are unchecked there. match_check.py: 494 of 501 words differ, and they follow from where the mesh
 * pointer lives: the original keeps it in its parm slot, sp+0x80, and reloads it at each of its 13 uses, while this
 * compiler keeps it in a callee-saved register, which moves every register, both loops' schedule and the frame's
 * spill slots. The frame size, the locals' slots (corner[3] at 0, the edges at 0x30 and 0x40, the normal at 0x50,
 * the unpacked normal at 0x60, the VU0 block at 0x70) and the statement order agree. */
#include "bsp.h"
#include "collision.h"
#include "model.h"

/* The unit vector of *v on VU0 (lqc2, vmul.xyzw, vaddy.x, vaddz.x, vrsqrt, vmulq.xyzw), as this builder's list path
 * does it inline; the block's fourth word is left as it was (verified from the original's words). */
static __inline__ void vu0_normalize_block(RwV3d *v)
{
    float block[4] __attribute__((aligned(16)));

    block[0] = v->x;
    block[1] = v->y;
    block[2] = v->z;
    __asm__ __volatile__(
        "lqc2 $vf1, %0\n\t"
        "vmul.xyzw $vf2, $vf1, $vf1\n\t"
        "vaddy.x $vf2, $vf2, $vf2\n\t"
        "vaddz.x $vf2, $vf2, $vf2\n\t"
        "vrsqrt Q, $vf0w, $vf2x\n\t"
        "vwaitq\n\t"
        "vmulq.xyzw $vf1, $vf1, Q\n\t"
        "sqc2 $vf1, %0\n\t"
        : "=m"(*(Vec4f *)block) : "0"(*(Vec4f *)block));
    v->x = block[0];
    v->y = block[1];
    v->z = block[2];
}

BspMesh *bsp_build_from_geometry(BspMesh *mesh, int unused, BspBuild *build)
{
    BspGeometry *geometry = build->geometry;
    BspPolygon *polygon;
    RwV3d corner[3];
    RwV3d edge0, edge1;
    RwV3d normal;
    RwV3d unpacked;
    float d0, d1, d2;
    unsigned short ia, ib, ic;
    int flags;

    /* the sector owner's word at +0x08: bit 0 picks a strip over a list (inferred) */
    flags = *(int *)((char *)rw_world_find_owner_of_sector(geometry) + 8);
    if (model_name_has_q_prefix(mesh->material) != 1) {
        return mesh;
    }
    if (flags & 1) {
        unsigned int i;

        for (i = 2; i < mesh->count; i++) {
            /* a strip: each triangle shares one index with the one before it (verified) */
            ia = mesh->indices[i - 2];
            ib = mesh->indices[i - 1];
            ic = mesh->indices[i];
            corner[0] = geometry->vertices[ia];
            corner[1] = geometry->vertices[ib];
            corner[2] = geometry->vertices[ic];
            edge0.x = corner[1].x - corner[0].x;
            edge0.y = corner[1].y - corner[0].y;
            edge0.z = corner[1].z - corner[0].z;
            edge1.x = corner[2].x - corner[0].x;
            edge1.y = corner[2].y - corner[0].y;
            edge1.z = corner[2].z - corner[0].z;
            normal.x = edge0.y * edge1.z - edge0.z * edge1.y;
            normal.y = edge0.z * edge1.x - edge0.x * edge1.z;
            normal.z = edge0.x * edge1.y - edge0.y * edge1.x;
            /* the strip path calls RenderWare's normaliser, the list path below does the same on VU0 (verified) */
            RwV3dNormalize(&normal, &normal);
            polygon = bsp_polygon_alloc();
            polygon->material = mesh->material;
            polygon->vertices[0].position = corner[0];
            polygon->vertices[1].position = corner[1];
            polygon->vertices[2].position = corner[2];
            normal_unpack_s8(&unpacked, geometry->normals[ia]);
            polygon->vertices[0].normal = unpacked;
            normal_unpack_s8(&unpacked, geometry->normals[ib]);
            polygon->vertices[1].normal = unpacked;
            normal_unpack_s8(&unpacked, geometry->normals[ic]);
            polygon->vertices[2].normal = unpacked;
            *(RwRGBA *)polygon->vertices[0].colour = geometry->colours[ia];
            *(RwRGBA *)polygon->vertices[1].colour = geometry->colours[ib];
            *(RwRGBA *)polygon->vertices[2].colour = geometry->colours[ic];
            polygon->vertices[0].u = geometry->texcoords[ia].x;
            polygon->vertices[0].v = geometry->texcoords[ia].y;
            polygon->vertices[1].u = geometry->texcoords[ib].x;
            polygon->vertices[1].v = geometry->texcoords[ib].y;
            polygon->vertices[2].u = geometry->texcoords[ic].x;
            polygon->vertices[2].v = geometry->texcoords[ic].y;
            /* the plane's offset: the mean of the three corners' distances along the normal (verified) */
            d0 = normal.x * polygon->vertices[0].position.x + normal.y * polygon->vertices[0].position.y
               + normal.z * polygon->vertices[0].position.z;
            d1 = normal.x * polygon->vertices[1].position.x + normal.y * polygon->vertices[1].position.y
               + normal.z * polygon->vertices[1].position.z;
            d2 = normal.x * polygon->vertices[2].position.x + normal.y * polygon->vertices[2].position.y
               + normal.z * polygon->vertices[2].position.z;
            *build->tree = bsp_insert_polygon(*build->tree, polygon, &normal, (d0 + d1 + d2) * 0.3333333f);
        }
    } else {
        unsigned int i;

        for (i = 0; i < mesh->count; i += 3) {
            /* a list: three indices a triangle (verified) */
            ia = mesh->indices[i];
            ib = mesh->indices[i + 1];
            ic = mesh->indices[i + 2];
            corner[0] = geometry->vertices[ia];
            corner[1] = geometry->vertices[ib];
            corner[2] = geometry->vertices[ic];
            edge0.x = corner[1].x - corner[0].x;
            edge0.y = corner[1].y - corner[0].y;
            edge0.z = corner[1].z - corner[0].z;
            edge1.x = corner[2].x - corner[0].x;
            edge1.y = corner[2].y - corner[0].y;
            edge1.z = corner[2].z - corner[0].z;
            normal.x = edge0.y * edge1.z - edge0.z * edge1.y;
            normal.y = edge0.z * edge1.x - edge0.x * edge1.z;
            normal.z = edge0.x * edge1.y - edge0.y * edge1.x;
            vu0_normalize_block(&normal);
            polygon = bsp_polygon_alloc();
            polygon->material = mesh->material;
            polygon->vertices[0].position = corner[0];
            polygon->vertices[1].position = corner[1];
            polygon->vertices[2].position = corner[2];
            normal_unpack_s8(&unpacked, geometry->normals[ia]);
            polygon->vertices[0].normal = unpacked;
            normal_unpack_s8(&unpacked, geometry->normals[ib]);
            polygon->vertices[1].normal = unpacked;
            normal_unpack_s8(&unpacked, geometry->normals[ic]);
            polygon->vertices[2].normal = unpacked;
            *(RwRGBA *)polygon->vertices[0].colour = geometry->colours[ia];
            *(RwRGBA *)polygon->vertices[1].colour = geometry->colours[ib];
            *(RwRGBA *)polygon->vertices[2].colour = geometry->colours[ic];
            polygon->vertices[0].u = geometry->texcoords[ia].x;
            polygon->vertices[0].v = geometry->texcoords[ia].y;
            polygon->vertices[1].u = geometry->texcoords[ib].x;
            polygon->vertices[1].v = geometry->texcoords[ib].y;
            polygon->vertices[2].u = geometry->texcoords[ic].x;
            polygon->vertices[2].v = geometry->texcoords[ic].y;
            d0 = normal.x * polygon->vertices[0].position.x + normal.y * polygon->vertices[0].position.y
               + normal.z * polygon->vertices[0].position.z;
            d1 = normal.x * polygon->vertices[1].position.x + normal.y * polygon->vertices[1].position.y
               + normal.z * polygon->vertices[1].position.z;
            d2 = normal.x * polygon->vertices[2].position.x + normal.y * polygon->vertices[2].position.y
               + normal.z * polygon->vertices[2].position.z;
            *build->tree = bsp_insert_polygon(*build->tree, polygon, &normal, (d0 + d1 + d2) * 0.3333333f);
        }
    }
    return mesh;
}
