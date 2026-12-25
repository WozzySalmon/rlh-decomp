/* fx_light.h: the lit-geometry (light) render pipeline of the 0x188fb8-0x18a000 code. Addresses from the disassembly
 * (verified); roles from the port's notes (inferred). */
#ifndef FX_LIGHT_H
#define FX_LIGHT_H
#include "rlh.h"
#include "renderware.h"
#include "model_instance.h"

int rwsky_light_pipeline_node_setup(ModelInstance *instance, RwMatrix **matrix_out);   /* 0x1890f0: the instance node's callback in slot 1 (the export's name; arguments verified from its words) */
int rwsky_light_pipeline_build_packet(ModelInstance *instance);   /* 0x189370: the render node's material callback in slot 4; returns 1 (the export's name; its only word used is the instance) */
void rw_sky2_emit_gs_state_packet(void);          /* 0x2360f8: material callback slot 5 (the export's name) */
void rw_sky2_node_callback_8(void) AT(0x236f58);  /* unnamed in the export: the callback in material slot 8 (open) */
void *fx_light_pipeline_create_instance(void);    /* 0x189988: the render node's pipeline, 0 on failure (verified shape) */
void fx_light_slots_apply_identity(void *sphere);   /* 0x189078: applies an identity matrix to all four light slots */
void *fx_light_pipeline_create(void);             /* 0x189b58: the instance pipeline wrapped around the render pipeline, 0 on failure (verified shape) */
void fx_light_pipeline_ensure(void);              /* 0x189c50: creates the lit-geometry pipeline once and caches it in the global at 0x4100e4 (verified from its words) */

/* Batch w22: install and remove that pipeline as the immediate-mode 3D pipeline of type 3. */
void fx_light_pipeline_activate(void);             /* 0x189c78: fx_light_pipeline_ensure, then RwIm3DSetRenderPipeline(pipeline, 3) (verified: the words) */
void fx_light_pipeline_restore_default(void);      /* 0x189ca0: RwIm3DSetRenderPipeline(rwsky_get_default_pipeline_for_type(3), 3) (verified: the words) */

void fx_light_slots_apply(RwMatrix *inverse, void *sphere, float scale, float inverse_scale);   /* 0x188fb8: submits each of the four light slots' lights (or the temporary UI light) to the renderer for an atomic (verified shape from the words) */
void fx_assign_nearest_lights_to_bounds(RpWorld *world);   /* 0x188cb0: fills the four light slots with the nearest switched-on lights around the world's box (inferred) */

/* The lit-geometry node's own static state (addresses from the words; roles inferred). */
extern MeshInstanceCache light_mesh_cache AT(0x410d60);   /* the instance's cache: word 0 set to 1, its data kept 0 */
extern RwRGBA light_material_colour AT_ABS(0x4100e0);         /* white: the default material's colour */
/* Where a RenderWare module's data is in its engine instance: the library's RwModuleInfo (its two-word shape is inferred: the
 * original's instruction order fits only a member of a record, not a plain int). */
typedef struct RwModuleInfo {
    int globals_offset;              /* +0x00 (verified use) */
    int instance_count;              /* +0x04 (inferred) */
} RwModuleInfo;
extern RwModuleInfo im3d_module AT(0x410be0);             /* the immediate-mode 3D module's: its block in the engine instance (0x3dd000) holds the format bytes the node reads (set by the library; role inferred) */

/* The default material the node builds once (0x41eb40), as RenderWare's RpMaterial at the offsets the words show. */
typedef struct LightDefaultMaterial {
    void *texture;               /* +0x00 RpMaterialSetTexture writes it */
    RwRGBA colour;               /* +0x04 white */
    void *pipeline;              /* +0x08 the pipeline the node is on (open) */
    RwV3d surface;               /* +0x0c {1,1,1} */
    short ref_count;             /* +0x18 1 (inferred) */
} LightDefaultMaterial;
extern LightDefaultMaterial light_default_material AT_ABS(0x41eb40);

/* The stand-in mesh header the node fills from the atomic and links to the instance (0x3dcc50). */
typedef struct LightMeshHeader {
    MeshHeader mesh;             /* +0x00 the flags, count and word the instance's draw-type code reads */
    unsigned short *indices;     /* +0x10 the one mesh's indices: RpMesh follows the header (inferred: RenderWare's
                                  * public layout) */
    unsigned int num_indices;    /* +0x14 (inferred) */
    void *material;              /* +0x18 the default material */
} LightMeshHeader;
extern LightMeshHeader light_mesh_header AT_ABS(0x3dcc50);

/* Which vertex attributes a packet carries. An enum of its own (inferred: the original keeps the value over the integer
 * writes, which a plain int's reads would not survive); RenderWare's RxInstanceFlags has these values. */
typedef enum LightAttributes {
    LIGHT_POSITION = 0x10,
    LIGHT_NORMAL = 0x20,
    LIGHT_COLOUR = 0x40,
    LIGHT_UV = 0x80
} LightAttributes;

/* The render node's record of the mesh it draws, as the material callback reads it (offsets verified from its loads). */
typedef struct LightInstance {
    char unknown_00[0x04];           /* +0x00 as ModelInstance's */
    char *shared_record;             /* +0x04 = ModelInstance.shared_record (verified: offset) */
    RpAtomic *atomic;                /* +0x08 */
    MeshHeader *mesh;                /* +0x0c */
    struct MeshInstanceCache *cache; /* +0x10 = ModelInstance.cache (verified: offset) */
    unsigned int flags;              /* +0x14 = ModelInstance.flags */
    unsigned int packed;             /* +0x18 = ModelInstance.packed */
    float scale;                     /* +0x1c */
    int morph_count;                 /* +0x20 */
    char unknown_24[0x04];           /* +0x24 nothing uses it by name; its meaning is open */
    unsigned char draw_flags, draw_type, bit6, texture_index;   /* +0x28 */
    unsigned short **indices;        /* +0x2c a record whose first word is the mesh's vertex index table */
    char **entry;                    /* +0x30 the mesh's cache entry: 0x18 bytes, then the LightPacketHeader */
    LightAttributes attributes;      /* +0x34 */
} LightInstance;

/* Where one attribute goes in the packet (24 bytes; the used fields verified, the rest from RenderWare's
 * rwPS2AllFieldRec, which has this shape: inferred). */
typedef struct LightField {
    int count;                       /* +0x00 vertices in a full batch */
    int morph_count;                 /* +0x04 */
    int offset;                      /* +0x08 from the packet's start, in quadwords */
    int morph_offset;                /* +0x0c */
    short skip;                      /* +0x10 from one batch to the next, in quadwords */
    short morph_skip;                /* +0x12 */
    short reverse;                   /* +0x14 how far back the last, short batch starts, in quadwords */
    unsigned char vu_offset;         /* +0x16 */
    unsigned char pad_17;            /* +0x17 pads the record to 24 bytes (inferred: rwPS2AllFieldRec) */
} LightField;
enum { LIGHT_FIELD_POSITION, LIGHT_FIELD_UV, LIGHT_FIELD_UV2, LIGHT_FIELD_COLOUR, LIGHT_FIELD_NORMAL };

/* The head of the mesh's cached packet (offsets verified; RenderWare's rwPS2AllResEntryHeader, inferred). */
typedef struct LightPacketHeader {
    int uses;                        /* +0x00 = PacketBuffer.uses, after the 0x18-byte resource entry header (inferred) */
    int register_count;              /* +0x04 = PacketBuffer.count (inferred) */
    char *data;                      /* +0x08 the packet */
    int count;                       /* +0x0c the mesh's vertices */
    unsigned int packed;             /* +0x10 = MeshInstanceData.packed (inferred: entry +0x28) */
    char unknown_14[0x04];           /* +0x14 nothing uses it by name; its meaning is open */
    int batch_size;                  /* +0x18 the most vertices in one batch */
    char unknown_1c[0x08];           /* +0x1c nothing uses it by name; its meaning is open */
    int start_morph_target;          /* +0x24 the atomic's start_morph_target when last drawn (verified use) */
    int end_morph_target;            /* +0x28 the atomic's end_morph_target when last drawn (verified use) */
    char unknown_2c[0x5c];           /* +0x2c up to the field records */
    LightField field[5];             /* +0x88 by LIGHT_FIELD_... */
} LightPacketHeader;

/* A vertex as the game hands it over (36 bytes; verified: the stride and the loads; RenderWare's RwIm3DVertex). */
typedef struct LightVertex {
    RwV3d position;                  /* +0x00 */
    RwRGBA colour;                   /* +0x0c */
    RwV3d normal;                    /* +0x10 */
    float u, v;                      /* +0x1c */
} LightVertex;

/* The index and vertex tables the mesh's format selects (0x3f90b0: 16 bytes, this file's own constant). */
extern const unsigned char light_vertex_table[0x18] AT_ABS(0x3f90b0);
#endif
