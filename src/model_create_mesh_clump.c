/* model_create_mesh_clump 0x1c2000: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since
 * dropping the f3 float pin fixed the cross product, moving the donor-atomic store after RpMaterialCreate fixed
 * the first two words, and tied copies on the two triangle-call pointers fixed the index bases, argument copies
 * and j increment).
 * Builds a clump of one atomic from a mesh: vertex_count positions (16-byte slots), triangle_count triples of vertex indices, optional texture coordinates, a texture slot (bitmap_slots; negative none) and a packed colour. The material is made with RpMaterialCreate; if `donor` (a clump) is given its first material's texture and surface properties are used, else the defaults (ambient 1, specular 0.05, diffuse 1) and the texture slot's texture (its word at +0x54 set to 2). The geometry (flags 0x70, +4 with a texture, +8 when `one`) gets the triangles (vertex indices and the material), vertex normals summed from the triangles' cross products, texture coordinates, per-vertex prelit colour (the colour's bytes reordered) or the material colour, the morph target's bounding sphere, and goes into a new clump with a frame identity and a child frame for the atomic. Returns the clump, 0 when the geometry could not be made (inferred from the words; roles inferred).
 * The triangle loop's second half reads the vertex indices at idx[i], [i+1], [i+2] (stride one, not three), as the original does, and every index load is unsigned (lhu) (verified from the words).
 * The packed colour is read as the low 32 bits of the header's word argument, so the frame and every stack slot are the original's without a header change (verified against the original's words). */
#include "model.h"
#include "bitmap.h"
#include "light.h"
#include "system.h"
#include "renderware.h"

typedef struct MeshVertex16 { float x, y, z, w; } MeshVertex16;   /* a position: 16 bytes a slot */
typedef struct MeshColour { unsigned char c[4]; } MeshColour;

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
    MeshColour cb;
    unsigned int lo;
    void *material;
    void *geometry;
    void *clump, *frame, *atomic, *child;
    void *skin, *donor_atomic;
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
    int i, j, k;
    unsigned int flags;
    unsigned short *idx = (unsigned short *)indices;

    /* nudge: a 32-bit view of the word argument without a 64-bit conversion */
    asm("" : "=r"(lo) : "0"(colour));
    memcpy(&cb, &lo, 4);
    material = RpMaterialCreate();
    donor_atomic = 0;
    if (donor) {
        void *donor_tex;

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
        unsigned short *ix;
        MeshVertex16 *p0, *p1, *p2;
        RwV3d *n0, *n1, *n2;
        unsigned short ia, ib, ic;
        /* nudge: pin most cross-product temporaries; f3 stays free so the cross.x
         subtraction lands in $f3 as in the original */
        register float f0 asm("$f0"), f1 asm("$f1"), f2 asm("$f2");
        float f3;
        register float f4 asm("$f4"), f5 asm("$f5"), f6 asm("$f6"), f7 asm("$f7");

        ix = (unsigned short *)(j * 2 + (int)idx);
        j += 3;
        { char *t = triangle;
          /* nudge: tied copies place the call arguments and the j increment
             as the original does; the ix input holds the third index load back */
          asm("" : "=r"(t) : "0"(t), "r"(ix));
          asm("" : "=r"(t) : "0"(t));
          RpGeometryTriangleSetVertexIndices(geometry, t, ix[0], ix[1], ix[2]); }
        { char *t2 = triangle;
          /* nudge: two tied copies put a1 before a0 at the material call */
          asm("" : "=r"(t2) : "0"(t2));
          asm("" : "=r"(t2) : "0"(t2));
          RpGeometryTriangleSetMaterial(geometry, t2, material); }
        triangle += 8;
        /* nudge: keep v1 free so the index base lands in v0 as in the original */
        asm volatile("" ::: "$3");
        ia = idx[i];
        ib = idx[i + 1];
        ic = idx[i + 2];
        p0 = (MeshVertex16 *)(ia * 16 + (int)position);
        p1 = (MeshVertex16 *)(ib * 16 + (int)position);
        p2 = (MeshVertex16 *)(ic * 16 + (int)position);
        n0 = &normals[ia];
        n1 = &normals[ib];
        n2 = &normals[ic];
        f5 = p1->z;
        f0 = p0->z;
        f4 = p2->z;
        f6 = p0->x;
        f5 = f5 - f0;
        f1 = p1->x;
        f4 = f4 - f0;
        f7 = p0->y;
        f3 = p1->y;
        f1 = f1 - f6;
        f2 = p2->y;
        f0 = p2->x;
        f3 = f3 - f7;
        f0 = f0 - f6;
        f2 = f2 - f7;
        f6 = f4 * f1;
        f7 = f0 * f3;
        f1 = f1 * f2;
        f3 = f3 * f4;
        f0 = f5 * f0;
        f2 = f2 * f5;
        f1 = f1 - f7;
        f3 = f3 - f2;
        f0 = f0 - f6;
        cross.z = f1;
        cross.x = f3;
        cross.y = f0;
        n0->x += cross.x; n0->y += cross.y; n0->z += cross.z;
        n1->x += cross.x; n1->y += cross.y; n1->z += cross.z;
        n2->x += cross.x; n2->y += cross.y; n2->z += cross.z;
    }
    {
        register int k asm("$16");
        for (k = 0; k < vertex_count; k++) {
        RwV3d unit;
        RwV3d *u = &unit;

        vertices[k].x = position[k].x;
        vertices[k].y = position[k].y;
        vertices[k].z = position[k].z;
        if (tex) {
            texcoords[k].u = uvs[k * 2];
            texcoords[k].v = uvs[k * 2 + 1];
        }
        if (prelit) {
            prelit[k * 4] = cb.c[2];
            prelit[k * 4 + 2] = cb.c[1];
            prelit[k * 4 + 1] = cb.c[0];
            prelit[k * 4 + 3] = cb.c[3];
        }
        unit.x = normals[k].x;
        u->y = normals[k].y;
        u->z = normals[k].z;
        unit_vector(&unit);
        normals[k].x = unit.x;
        normals[k].y = u->y;
        normals[k].z = u->z;
        }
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
