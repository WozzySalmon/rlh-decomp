/* bsp_build_from_geometry 0x188448: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since it is
 * written with RenderWare's vector macros, the inline VU0 normalise with a 16-byte word as its buffer, and each loop's own
 * variables).
 * The per-mesh callback bsp_build_for_atomic hands RenderWare's for-all-meshes
 * walk: for each triangle of the geometry it builds a polygon record (the mesh's material, the three corners with
 * their position, packed normal, colour and texture coordinate) and inserts it into the plane tree. A strip, when
 * bit 0 of the sector owner's flags is set, steps its three indices by one; otherwise the mesh is a list and they
 * step by three. The face normal is the cross product of the first corner's two edges, the plane's offset the mean
 * of the three corners' distances along it. Returns the mesh (verified from the words; the flag's and the arrays'
 * roles inferred). */
#include "bsp.h"
#include "collision.h"
#include "model.h"
#include "maths.h"

/* RenderWare's vector macros, RwV3dSub and RwV3dCrossProduct (inferred: the original finishes one's stores before the
 * next one's loads). */
#define V3D_SUB(o, a, b) do { \
    (o)->x = (a)->x - (b)->x; \
    (o)->y = (a)->y - (b)->y; \
    (o)->z = (a)->z - (b)->z; \
} while (0)
#define V3D_CROSS(o, a, b) do { \
    (o)->x = (a)->y * (b)->z - (a)->z * (b)->y; \
    (o)->y = (a)->z * (b)->x - (a)->x * (b)->z; \
    (o)->z = (a)->x * (b)->y - (a)->y * (b)->x; \
} while (0)

BspMesh *bsp_build_from_geometry(BspMesh *mesh, int unused, BspBuild *build)
{
    BspGeometry *geometry = build->geometry;
    RwV3d corner[3];
    RwV3d edge0, edge1;
    RwV3d normal;
    RwV3d unpacked;
    int flags;

    /* the sector owner's word at +0x08: bit 0 picks a strip over a list (inferred) */
    flags = *(int *)((char *)rw_world_find_owner_of_sector(geometry) + 8);
    if (model_name_has_q_prefix(mesh->material) != 1) {
        return mesh;
    }
    if (flags & 1) {
        unsigned int i;

        for (i = 2; i < mesh->count; i++) {
            BspPolygon *polygon;
            float d0, d1, d2;
            unsigned short ia, ib, ic;

            /* a strip: each triangle shares one index with the one before it (verified) */
            ia = mesh->indices[i - 2];
            ib = mesh->indices[i - 1];
            ic = mesh->indices[i];
            corner[0] = geometry->vertices[ia];
            corner[1] = geometry->vertices[ib];
            corner[2] = geometry->vertices[ic];
            V3D_SUB(&edge0, &corner[1], &corner[0]);
            V3D_SUB(&edge1, &corner[2], &corner[0]);
            V3D_CROSS(&normal, &edge0, &edge1);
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
            polygon->vertices[1].u = geometry->texcoords[ib].x;
            polygon->vertices[2].u = geometry->texcoords[ic].x;
            polygon->vertices[0].v = geometry->texcoords[ia].y;
            polygon->vertices[1].v = geometry->texcoords[ib].y;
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
            BspPolygon *polygon;
            float d0, d1, d2;
            unsigned short ia, ib, ic;

            /* a list: three indices a triangle (verified) */
            ia = mesh->indices[i];
            ib = mesh->indices[i + 1];
            ic = mesh->indices[i + 2];
            corner[0] = geometry->vertices[ia];
            corner[1] = geometry->vertices[ib];
            corner[2] = geometry->vertices[ic];
            V3D_SUB(&edge0, &corner[1], &corner[0]);
            V3D_SUB(&edge1, &corner[2], &corner[0]);
            V3D_CROSS(&normal, &edge0, &edge1);
            vec3_normalize_xyzw_inline(&normal);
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
            polygon->vertices[1].u = geometry->texcoords[ib].x;
            polygon->vertices[2].u = geometry->texcoords[ic].x;
            polygon->vertices[0].v = geometry->texcoords[ia].y;
            polygon->vertices[1].v = geometry->texcoords[ib].y;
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
