/* model_create_mesh_clump 0x1c2000: UNCHECKED (match_check.py: NO MATCH, 346 words differ, ours 350 words,
 * original 348; the vertex indices are read as unsigned short, which is what the original's lhu loads show (done:
 * 345 words differ before); what is still left is mostly the frame, 240 bytes against the original's 272: the
 * original spills donor_atomic, morph, vertices, uvs and a pointer to the bounding sphere to the stack (0x50,
 * 0x54, 0x58, 0x5c, 0x60) where ours keeps them in registers, so its offsets and its register allocation differ
 * throughout, and the vertex loop's copy order differs too; the original also takes colour as a 32-bit word (the
 * header declares unsigned long; with it 32-bit the count did not change, so it is a header fix for a later
 * pass)).
 * Builds a clump of one atomic from a mesh: vertex_count positions (16-byte slots), triangle_count triples of vertex indices, optional texture coordinates, a texture slot (bitmap_slots; negative none) and a packed colour. The material is made with RpMaterialCreate; if `donor` (a clump) is given its first material's texture and surface properties are used, else the defaults (ambient 1, specular 0.05, diffuse 1) and the texture slot's texture (its filter mode, at +0x54, set to 2). The geometry (flags 0x70, +4 with a texture, +8 when `one`) gets the triangles (vertex indices and the material), vertex normals summed from the triangles' cross products, texture coordinates, per-vertex prelit colour (the colour's bytes reordered) or the material colour, the morph target's bounding sphere, and goes into a new clump with a frame identity and a child frame for the atomic. Returns the clump, 0 when the geometry could not be made (inferred from the words; roles inferred).
 * The triangle loop's second half reads the vertex indices at idx[i], [i+1], [i+2] (stride one, not three), as the original does, and every index load is unsigned (lhu) (verified from the words). */
#include "model.h"
#include "bitmap.h"
#include "light.h"
#include "system.h"
#include "renderware.h"

typedef struct MeshVertex16 { float x, y, z, w; } MeshVertex16;   /* a position: 16 bytes a slot */

/* RpMaterial, RpGeometry and RpMorphTarget, which renderware.h describes (offsets verified from the loads). */
#define GEOMETRY_MATERIALS(g) (((RpGeometry *)(g))->materials)   /* item 0 is the material (verified: lw 0(v1) then the texture at 0 and the surface at 12 of it, +0x9c) */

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

void *model_create_mesh_clump(int vertex_count, float *positions, int triangle_count, short *indices, float *uvs, int texture, unsigned long colour, int one, int donor)
{
    MeshVertex16 *position = (MeshVertex16 *)positions;
    unsigned char *colour_bytes = (unsigned char *)&colour;
    void *material;
    void *geometry;
    void *clump, *frame, *atomic, *child;
    void *skin, *donor_atomic = 0;
    void *tex = 0;
    RpMorphTarget *morph;
    char *triangle;
    RwV3d *vertices, *normals;
    float *texcoords = 0;
    unsigned char *prelit;
    int i, j, k;
    unsigned int flags;
    unsigned short *idx = (unsigned short *)indices;

    material = RpMaterialCreate();
    if (donor) {
        void *donor_tex;

        skin = model_find_skin((void *)donor);
        donor_atomic = model_find_geometry((void *)donor);
        if (skin || donor_atomic) {
            void *first = GEOMETRY_MATERIALS(ATOMIC_GEOMETRY(donor_atomic))[0];   /* was [0][0], one load too many: a behaviour difference (batch r772) */

            tex = ((RpMaterial *)first)->texture;
            ((RpMaterial *)material)->surfaceProps = ((RpMaterial *)first)->surfaceProps;
        }
    }
    if (!tex) {
        RwSurfaceProperties surface;

        surface.ambient = 1.0f;
        surface.specular = 0.05f;
        surface.diffuse = 1.0f;
        ((RpMaterial *)material)->surfaceProps = surface;
        if (texture >= 0) {
            tex = bitmap_slots[texture];
            if (tex)
                ((RwTexture *)tex)->filter_mode = 2;
        }
    }
    RpMaterialSetTexture(material, tex);
    flags = tex ? 0x74 : 0x70;
    if (one)
        flags |= 8;
    geometry = RpGeometryCreate(vertex_count, triangle_count, flags);
    if (!geometry)
        return 0;
    morph = ((RpGeometry *)geometry)->morphTarget;
    vertices = morph->verts;
    triangle = (char *)((RpGeometry *)geometry)->triangles;
    normals = morph->normals;
    if (tex)
        texcoords = (float *)((RpGeometry *)geometry)->texCoords[0];
    prelit = (unsigned char *)((RpGeometry *)geometry)->preLitLum;
    if (!prelit) {
        RwRGBA rgba;

        rgba.red = colour_bytes[2];
        rgba.blue = colour_bytes[1];
        rgba.green = colour_bytes[0];
        rgba.alpha = colour_bytes[3];
        ((RpMaterial *)material)->color = rgba;
    }
    memset(normals, 0, vertex_count * 12);
    for (i = 0, j = 0; i < triangle_count; i++) {
        unsigned short *ix = idx + j;
        RwV3d cross;
        MeshVertex16 *p0, *p1, *p2;
        RwV3d *n;

        j += 3;
        RpGeometryTriangleSetVertexIndices(geometry, triangle, ix[0], ix[1], ix[2]);
        RpGeometryTriangleSetMaterial(geometry, triangle, material);
        triangle += 8;
        p0 = &position[idx[i]];
        p1 = &position[idx[i + 1]];
        p2 = &position[idx[i + 2]];
        cross.x = (p1->y - p0->y) * (p2->z - p0->z) - (p2->y - p0->y) * (p1->z - p0->z);
        cross.y = (p1->z - p0->z) * (p2->x - p0->x) - (p2->z - p0->z) * (p1->x - p0->x);
        cross.z = (p1->x - p0->x) * (p2->y - p0->y) - (p2->x - p0->x) * (p1->y - p0->y);
        n = &normals[idx[i]];
        n->x += cross.x; n->y += cross.y; n->z += cross.z;
        n = &normals[idx[i + 1]];
        n->x += cross.x; n->y += cross.y; n->z += cross.z;
        n = &normals[idx[i + 2]];
        n->x += cross.x; n->y += cross.y; n->z += cross.z;
    }
    for (k = 0; k < vertex_count; k++) {
        RwV3d unit;

        vertices[k].x = position[k].x;
        vertices[k].y = position[k].y;
        vertices[k].z = position[k].z;
        if (tex) {
            texcoords[k * 2] = uvs[k * 2];
            texcoords[k * 2 + 1] = uvs[k * 2 + 1];
        }
        if (prelit) {
            prelit[k * 4] = colour_bytes[2];
            prelit[k * 4 + 2] = colour_bytes[1];
            prelit[k * 4 + 1] = colour_bytes[0];
            prelit[k * 4 + 3] = colour_bytes[3];
        }
        unit = normals[k];
        unit_vector(&unit);
        normals[k] = unit;
    }
    {
        RwSphere sphere;

        rw_vertices_bounding_sphere(morph, &sphere);
        morph->boundingSphere = sphere;
    }
    RpGeometryUnlock(geometry);
    clump = RpClumpCreate();
    frame = RwFrameCreate();
    RwFrameLoadIdentity(frame);
    ((RpClump *)clump)->frame = frame;
    atomic = RpAtomicCreate();
    if (donor_atomic)
        child = RwFrameCreate();
    else
        child = RwFrameCreate();
    RpAtomicSetFrame(atomic, child);
    RpAtomicSetGeometry(atomic, geometry, 0);
    RpClumpAddAtomic(clump, atomic);
    RwFrameAddChild(((RpClump *)clump)->frame, child);
    return clump;
}
