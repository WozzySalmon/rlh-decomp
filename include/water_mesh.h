/* water_mesh.h: the RenderWare geometry fields the water code reads. Offsets from the disassembly (verified). */
#ifndef WATER_MESH_H
#define WATER_MESH_H
#include "water.h"

typedef struct WaterMorph {
    void *parent_geometry;       /* +0x00 RpMorphTarget.parentGeom (verified: renderware.h) */
    RwSphere bounding_sphere;    /* +0x04 */
    RwV3d *vertices;             /* +0x14 */
    RwV3d *normals;              /* +0x18 */
} WaterMorph;

typedef struct WaterMeshGeometry {
    unsigned char type, sub_type, object_flags, private_flags;   /* +0x00 as RpGeometry */
    void *parent;                /* +0x04 */
    unsigned int flags;          /* +0x08 */
    unsigned short lock_flags, ref_count;   /* +0x0c */
    int num_triangles, num_vertices, morph_count, num_tex_coord_sets;   /* +0x10 */
    void *materials;             /* +0x20 */
    int num_materials, material_space;   /* +0x24 */
    unsigned short *triangles;   /* +0x2c four u16 per triangle: three vertex indices and one more (verified) */
    void *pre_lit_lum;           /* +0x30 the prelit colours, = RpGeometry.pre_lit_lum (verified: offset) */
    float *uvs;                  /* +0x34 two floats per vertex, or 0 */
    float *uvs_more[7];          /* +0x38 texture coordinate sets 1-7 (verified: offset) */
    float surface_props[3];      /* +0x54 */
    void *mesh;                  /* +0x60 the mesh header */
    void *rep_entry;             /* +0x64 */
    WaterMorph *morph;           /* +0x68 */
} WaterMeshGeometry;

typedef struct WaterMeshAtomic { unsigned char type, sub_type, flags, private_flags;   /* +0x00 as RpAtomic */
 void *frame;                    /* +0x04 */
 char unknown_08[0x10];          /* +0x08 links, sync and resource entry (inferred) */WaterMeshGeometry *geometry; } WaterMeshAtomic;

/* A water grid's model record, as water_ripple_step reaches the geometry:
 * the pointer at +8 sits 0x28 after the geometry pointer (verified: the
 * loads; the record's own type is open). */
typedef struct WaterModel { char unknown_00[0x08];          /* +0x00 nothing reads it; the record's type is open (verified: by name) */char *inner; } WaterModel;

#endif
