/* water_mesh.h: the RenderWare geometry fields the water code reads. Offsets from the disassembly (verified). */
#ifndef WATER_MESH_H
#define WATER_MESH_H
#include "water.h"

typedef struct WaterMorph {
    char unknown_00[0x14];
    RwV3d *vertices;             /* +0x14 */
    RwV3d *normals;              /* +0x18 */
} WaterMorph;

typedef struct WaterMeshGeometry {
    char unknown_00[0x2c];
    unsigned short *triangles;   /* +0x2c four u16 per triangle: three vertex indices and one more (verified) */
    char unknown_30[0x04];
    float *uvs;                  /* +0x34 two floats per vertex, or 0 */
    char unknown_38[0x30];
    WaterMorph *morph;           /* +0x68 */
} WaterMeshGeometry;

typedef struct WaterMeshAtomic { char unknown_00[0x18]; WaterMeshGeometry *geometry; } WaterMeshAtomic;

/* A water grid's model record, as water_ripple_step reaches the geometry:
 * the pointer at +8 sits 0x28 after the geometry pointer (verified: the
 * loads; the record's own type is open). */
typedef struct WaterModel { char unknown_00[0x08]; char *inner; } WaterModel;

#endif
