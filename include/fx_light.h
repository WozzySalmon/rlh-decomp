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
extern MeshInstanceCache light_mesh_cache AT_ABS(0x410d60);   /* the instance's cache: word 0 set to 1, its data kept 0 */
extern RwRGBA light_material_colour AT_ABS(0x4100e0);         /* white: the default material's colour */
extern int rw_mesh_plugin_offset AT(0x410be0);            /* the offset in RenderWare's engine instance (0x3dd000) of the block the node reads its format byte from (set by the library; role open) */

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
    char unknown_10[0x08];       /* +0x10 */
    void *material;              /* +0x18 the default material */
} LightMeshHeader;
extern LightMeshHeader light_mesh_header AT_ABS(0x3dcc50);

/* The words the material callback reads after a ModelInstance's (offsets verified from its loads; roles open). */
typedef struct LightNodeExtra {
    void **index_record;             /* +0x2c a record whose first word is the mesh's vertex index table */
    void **mesh_data;                /* +0x30 the mesh's data record (LightMeshData) */
    unsigned int attributes;         /* +0x34 which vertex attributes this packet carries */
} LightNodeExtra;

/* The mesh data record the callback unpacks into the instance's buffers (verified offsets, roles inferred/open). */
typedef struct LightMeshData {
    char unknown_00[0x08];
    void *dest;                      /* +0x08 the unpacked buffers' base */
    int count;                       /* +0x0c how many vertices the mesh has */
    char unknown_10[0x08];
    int strip_length;                /* +0x18 the longest strip, compared with what is left */
    char unknown_1c[0x6c];
    int xyz_end;                     /* +0x88 the xyz cluster's strip length */
    char unknown_8c[0x04];
    int xyz_cluster;                 /* +0x90 the xyz cluster, in 16-byte units */
    char unknown_94[0x04];
    short xyz_advance;               /* +0x98 the buffer's step after a strip */
    char unknown_9a[0x02];
    short xyz_back;                  /* +0x9c the step back to a strip's start */
    int uv_end;                      /* +0xa0 the uv cluster's strip length */
    char unknown_a4[0x04];
    int uv_cluster;                  /* +0xa8 the uv cluster, in 16-byte units */
    char unknown_ac[0x04];
    unsigned short uv_advance;       /* +0xb0 */
    char unknown_b2[0x02];
    short uv_back;                   /* +0xb4 */
    char unknown_b6[0x1a];
    int colour_end;                  /* +0xd0 the colour cluster's strip length */
    char unknown_d4[0x04];
    int colour_cluster;              /* +0xd8 the colour cluster, in 16-byte units */
    char unknown_dc[0x04];
    short colour_advance;            /* +0xe0 */
    char unknown_e2[0x02];
    short colour_back;               /* +0xe4 */
    int colour_f_end;                /* +0xe8 the float-colour cluster's strip length */
    char unknown_ec[0x04];
    int colour_f_cluster;            /* +0xf0 the float-colour cluster, in 16-byte units */
    char unknown_f4[0x08];
    short colour_f_back;             /* +0xfc */
} LightMeshData;

/* The index and vertex tables the mesh's format selects (0x3f90b0: 16 bytes, this file's own constant). */
extern const unsigned char light_vertex_table[0x18] AT_ABS(0x3f90b0);
#endif
