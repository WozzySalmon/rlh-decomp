/* model_create_mesh_clump 0x1c2000: UNCHECKED (match_check.py: NO MATCH, 11 words differ, ours 348 words, original
 * 348; the triangle's three vertex numbers load in another order, and with them the index's address and the second
 * corner's swap v0 and v1).
 * Builds a clump of one atomic from a mesh: vertex_count positions (16-byte slots), triangle_count triples of
 * vertex indices, optional texture coordinates, a texture slot (bitmap_slots; negative none) and a packed colour.
 * The material is made with RpMaterialCreate; if `donor` (a clump) is given its first material's texture and
 * surface properties are used, else the defaults (ambient 1, specular 0.05, diffuse 1) and the texture slot's
 * texture (its word at +0x54 set to 2). The geometry (flags 0x70, +4 with a texture, +8 when `one`) gets the
 * triangles (vertex indices and the material), vertex normals summed from the triangles' cross products, texture
 * coordinates, per-vertex prelit colour (the colour's bytes reordered) or the material colour, the morph target's
 * bounding sphere, and goes into a new clump with a frame identity and a child frame for the atomic. Returns the
 * clump, 0 when the geometry could not be made (inferred from the words; roles inferred). The triangle loop's
 * second half reads the vertex indices at idx[i], [i+1], [i+2] (stride one, not three), as the original does, and
 * every index load is unsigned (lhu) (verified from the words). */
#include "model.h"
#include "bitmap.h"
#include "light.h"
#include "system.h"
#include "renderware.h"

typedef struct MeshVertex16 { float x, y, z, w; } MeshVertex16;   /* a position: 16 bytes a slot */

/* v must be 16-byte aligned with 16 bytes of room (lqc2 / sqc2 move all four words). */
static inline void unit_vector(RwV3d *v)
{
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
        : : "r"(v) : "memory");
}

void *model_create_mesh_clump(int vertex_count, float *positions, int triangle_count, short *indices, float *uvs, int texture, MeshColour cb, int one, int donor)
{
    MeshVertex16 *position = (MeshVertex16 *)positions;
    void *material;
    void *geometry;
    void *clump, *frame, *child;
    void *skin, *donor_atomic = 0;
    void *tex = 0;
    RpMorphTarget *morph;
    char *triangle;
    RwV3d *vertices, *normals;
    RwTexCoords *texcoords;
    RwV3d cross;
    union {
        RwSurfaceProperties surface;
        RwRGBA rgba;
        RwSphere sphere;
    } scratch;
    unsigned char *prelit;
    int i, j;
    unsigned int flags;
    unsigned short *idx = (unsigned short *)indices;

    material = RpMaterialCreate();
    if (donor) {

        skin = model_find_skin((void *)donor);
        {
            void *dg = model_find_geometry((void *)donor);
            if (skin || dg) {
            void *first = ((RpGeometry *)ATOMIC_GEOMETRY(dg))->materials[0];

            tex = ((RpMaterial *)(first))->texture;
            ((RpMaterial *)(material))->surfaceProps = ((RpMaterial *)(first))->surfaceProps;
            }
            donor_atomic = dg;
        }
    }
    if (!tex) {
        scratch.surface.ambient = 1.0f;
        scratch.surface.specular = 0.05f;
        scratch.surface.diffuse = 1.0f;
        ((RpMaterial *)(material))->surfaceProps = scratch.surface;
        if (texture >= 0) {
            tex = bitmap_slots[texture];
            if (tex)
                ((RwTexture *)(tex))->filter_mode = 2;
        }
    }
    RpMaterialSetTexture(material, tex);
    flags = tex ? 0x74 : 0x70;
    if (one)
        flags |= 8;
    geometry = RpGeometryCreate(vertex_count, triangle_count, flags);
    if (!geometry)
        return 0;
    morph = ((RpGeometry *)(geometry))->morphTarget;
    vertices = ((RpMorphTarget *)(morph))->verts;
    triangle = (char *)((RpGeometry *)(geometry))->triangles;
    normals = ((RpMorphTarget *)(morph))->normals;
    if (tex)
        texcoords = ((RpGeometry *)(geometry))->texCoords[0];
    prelit = (unsigned char *)((RpGeometry *)(geometry))->preLitLum;
    if (!prelit) {
        scratch.rgba.red = cb.c[2];
        scratch.rgba.blue = cb.c[1];
        scratch.rgba.green = cb.c[0];
        scratch.rgba.alpha = cb.c[3];
        ((RpMaterial *)(material))->color = scratch.rgba;
    }
    memset(normals, 0, vertex_count * 12);
    for (i = 0, j = 0; i < triangle_count; i++) {
        unsigned short ia, ib, ic;
        float ax, ay, az, bx, by, bz;

        RpGeometryTriangleSetVertexIndices(geometry, triangle, idx[j], idx[j + 1], idx[j + 2]);
        j += 3;
        RpGeometryTriangleSetMaterial(geometry, triangle, material);
        triangle += 8;
        ia = idx[i];
        ib = idx[i + 1];
        ic = idx[i + 2];
        ax = position[ib].x - position[ia].x;
        ay = position[ib].y - position[ia].y;
        az = position[ib].z - position[ia].z;
        bx = position[ic].x - position[ia].x;
        by = position[ic].y - position[ia].y;
        bz = position[ic].z - position[ia].z;
        cross.x = ay * bz - by * az;
        cross.y = az * bx - bz * ax;
        cross.z = ax * by - bx * ay;
        normals[ia].x += cross.x;
        normals[ia].y += cross.y;
        normals[ia].z += cross.z;
        normals[ib].x += cross.x;
        normals[ib].y += cross.y;
        normals[ib].z += cross.z;
        normals[ic].x += cross.x;
        normals[ic].y += cross.y;
        normals[ic].z += cross.z;
    }
    for (i = 0; i < vertex_count; i++) {
        RwV3d unit;
        RwV3d *u = &unit;

        vertices[i].x = position[i].x;
        vertices[i].y = position[i].y;
        vertices[i].z = position[i].z;
        if (tex) {
            texcoords[i].u = uvs[i * 2];
            texcoords[i].v = uvs[i * 2 + 1];
        }
        if (prelit) {
            prelit[i * 4] = cb.c[2];
            prelit[i * 4 + 2] = cb.c[1];
            prelit[i * 4 + 1] = cb.c[0];
            prelit[i * 4 + 3] = cb.c[3];
        }
        unit.x = normals[i].x;
        u->y = normals[i].y;
        u->z = normals[i].z;
        unit_vector(&unit);
        normals[i].x = unit.x;
        normals[i].y = u->y;
        normals[i].z = u->z;
        }
    {
        rw_vertices_bounding_sphere(morph, &scratch.sphere);
        ((RpMorphTarget *)(morph))->boundingSphere = scratch.sphere;
    }
    RpGeometryUnlock(geometry);
    clump = RpClumpCreate();
    frame = RwFrameCreate();
    RwFrameLoadIdentity(frame);
    ((RpClump *)(clump))->frame = frame;
    {
        void *at = RpAtomicCreate();
        if (donor_atomic)
            child = RwFrameCreate();
        else
            child = RwFrameCreate();
        RpAtomicSetFrame(at, child);
        RpAtomicSetGeometry(at, geometry, 0);
        RpClumpAddAtomic(clump, at);
        RwFrameAddChild(((RpClump *)(clump))->frame, child);
    }
    return clump;
}
