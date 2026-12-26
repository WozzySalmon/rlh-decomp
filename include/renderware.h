/* renderware.h: what the game keeps about RenderWare objects. */
#ifndef RENDERWARE_H
#define RENDERWARE_H
#include "rlh.h"
#include "maths.h"

/* The offset of the game's name plugin in a RenderWare object (gp-0x68e8,
 * set at startup; verified as an offset by model_name_get and
 * hit_surface_word). */
extern int name_plugin_offset AT(0x410688);

/* The offset of the effects material plugin's 8 bytes in a material (gp-0x6f00,
 * set when fx_material_plugin_register runs; verified as an offset). */
extern int fx_material_plugin_offset AT(0x410070);
/* The plugin's data in a material: a word, then four colour bytes at +4 (inferred). */
typedef struct FxMaterialData {
    int word;                    /* +0x00 cleared by the constructor (verified); the alpha setting (inferred) */
    unsigned char colour[4];     /* +0x04 set to 0x80 each (verified) */
} FxMaterialData;
void *fx_material_plugin_data(void *material);   /* 0x1804d8 */
void *fx_material_plugin_ctor(void *material);   /* 0x180480 */
int fx_material_plugin_register(void);           /* 0x180440 (return value open) */
void *fx_pipeline_create(void);                  /* 0x1803f0: the effects material pipeline, 0 on failure (inferred from fx_pipelines_create) */
int RpAtomicRegisterPlugin(int size, int plugin_id, void *constructor, void *destructor, void *copy);   /* 0x21d800: the export's name; returns the plugin data's offset (five arguments verified from the call) */
void *fx_material_plugin_dtor(void *material) AT_FN(0x1804d0);   /* unnamed: the second routine in fx_material_plugin_ctor's export range, returns its argument (verified) */
void *fx_pipeline_build(void *locked);   /* 0x1801a0: builds the effects pipelines and keeps them in two globals; takes the locked pipeline fx_pipeline_create made but the words never read it (inferred), returns the pipeline or 0 */
extern void *fx_material_node_pipeline AT(0x41005c);   /* the effects pipeline's material node pipeline (id 0x114), the inner pipeline of the finished one (verified use, role inferred; stored in fx_pipeline_build, gp-relative outside delay slots, so that file owns it) */
extern void *fx_built_pipeline AT(0x410058);   /* the finished effects pipeline, kept by fx_pipeline_build (verified: its store in a delay slot, so another file's) */
extern void *fx_vu_code_array[32] AT(0x313198);   /* the VU code pointers handed to the effects material node (32 entries verified) */
int fx_mat_bridge(void *instance);   /* 0x17f8f8: material callback slot 5 of the effects material node: writes the draw packet (the export's name; the argument is a ModelInstance) */
/* The skinned and static effects pipelines' nodes (callback addresses are the export's names). */
typedef struct RxPipelineHeader {
    char unknown_00[0x2c];       /* +0x00 RxPipeline's lock, node and cluster words, up to its plugin id (inferred:
                                  * RenderWare's public layout) */
    int plugin_id;               /* +0x2c RxPipeline.pluginId: 0x116 (the skin plugin) for the effect and overlay
                                  * nodes, 1 for the light node's (verified stores; RenderWare's name, inferred) */
    int plugin_data;             /* +0x30 RxPipeline.pluginData, set to 1 (verified store; RenderWare's name, inferred) */
} RxPipelineHeader;
extern void *fx_skinned_vu_code_array[32] AT(0x313218);   /* the VU code pointers handed to the skinned effects node (verified: 32 entries) */
extern void *fx_static_vu_code_array[32] AT(0x313298);    /* the same for the growth effect's node (verified: 32 entries) */
struct ModelInstance;   /* model_instance.h */
int fx_pipeline_node_instance(struct ModelInstance *instance, RwMatrix **matrix_out);   /* 0x1804e8: the effects pipeline's instance callback (the export's name; verified signature: its definition) */
int fx_pipeline_node_fill_vertices_and_weights(struct ModelInstance *instance, RwMatrix **matrix_out);   /* 0x1808b0: material callback slot 3 of the skinned effects node (the export's name; verified signature: its definition) */
int fx_pipeline_node_render(void *instance);   /* 0x180930: material callback slot 5 of the effects nodes: writes the draw packet (the export's name; the argument is a ModelInstance) */
int RpSkinGetNumBones(void *skin);   /* 0x1f2e08 */
float *rw_skin_compute_bone_matrices(void *atomic, void *skin);   /* 0x1f33a0: the atomic's bone matrices, 64 bytes each (roles inferred) */
void *RwMatrixOrthoNormalize(RwMatrix *dst, RwMatrix *src);   /* 0x23d098 (result unused) */
void rwsky_dma_register_buffer(void *buffer);   /* 0x24d108 */
/* The draw state the effects node reads and writes (roles open, offsets verified). */
extern int draw_state_a AT(0x410fac);                  /* with draw_alpha_flag, sets bit 6 of draw_state_bits */
extern int draw_alpha_flag AT(0x410fb0);               /* 1 when the instance's alpha byte is not 255 (verified: fx_pipeline_node_render) */
extern unsigned long long draw_state_bits AT(0x410f40);   /* bit 6 set when alpha is drawn; its low bits go into the GS word at draw_gs_quad[1] */
extern unsigned int draw_gs_quad[4] AT(0x3e1b70);      /* a quad copied into the packet; bits 15-25 of word 1 are set from draw_state_bits | the instance's draw type */
extern unsigned long long draw_regs_a AT(0x410f08);    /* bit 0 picks the packet's second form; the low word goes in a packet quad (open) */
extern unsigned long long draw_regs_b AT(0x410f20);    /* a quad's low half (open) */
extern unsigned long long draw_regs_c AT(0x410f28);    /* a quad's low half (open) */
extern int draw_dma_ref AT(0x410fd8);                  /* the data reference last written to a packet (verified: compared, then stored) */
extern void *draw_last_raster AT(0x410fa8);            /* the raster the GS texture state was last set from: world_material_bridge and fx_static_node_render compare it, then store it (verified use; role inferred) */
extern unsigned long long draw_frame_word AT(0x410f00);   /* a 64-bit GS value fx_static_node_render uploads as packet word 0x4d, its high word replaced by the material's flag word (verified use; role open) */
extern unsigned long long draw_zbuf_word AT(0x410ef8);    /* the same, uploaded as packet word 0x4f (verified use; role open) */
extern unsigned long long draw_offset_word AT(0x410f10);  /* the same, uploaded as packet word 0x19 (verified use; role open) */
extern int draw_colour_flag AT(0x410f54);              /* bit 0 picks one of two words the draw uploads as packet word 0x41; capture_copy_framebuffer tests it too (verified use; role open) */
void *fx_skinned_render_node_create(void);       /* 0x1813e0 */
void *fx_skinned_instance_node_create(void *inner);   /* 0x181310: the pipeline around the node (verified) */
void *fx_skinned_pipeline_build(void);           /* 0x181578: the skinned effects pipeline, 0 on failure (inferred from fx_pipelines_create) */
int fx_pipelines_create(void);                   /* 0x17f348: builds both pipelines; 0 on success, 1 (after destroying both) if either failed (verified) */
int fx_pipelines_destroy(void);                  /* 0x17f390: returns 0 (verified) */
void *fx_material_attach_pipeline(void *material, FxMaterialData *data);           /* 0x17f3d8: returns the material (verified) */
void *fx_material_attach_skinned_pipeline(void *material, FxMaterialData *data);   /* 0x17f430: returns the material (verified) */
void fx_material_set_alpha_value(void *material, float alpha);   /* 0x17f488 */
void fx_material_set_colour(void *material, unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha);   /* 0x17f4b8 */

/* RenderWare's bounding box: the largest corner first (verified:
 * model_is_helper_atomic builds one with RwBBoxInitialize / RwBBoxAddPoint;
 * the order is RenderWare's own, sup then inf). */
typedef struct RwBBox {
    RwV3d sup;                   /* +0x00 */
    RwV3d inf;                   /* +0x0c */
} RwBBox;

/* RenderWare's colour: four bytes, 0xffffffff at creation (verified: RpMaterialCreate writes them with one
 * swl/swr pair, and the material code reads the alpha byte at +0x07). */
typedef struct RwRGBA {
    unsigned char red, green, blue, alpha;   /* +0x00 */
} RwRGBA;

/* RenderWare's sphere: a centre and a radius at +0xc, 16 bytes (layout verified: camera_sphere_visible fills one
 * on its stack for RwCameraFrustumTestSphere, and rw_vertices_bounding_sphere writes one into a morph target). */
typedef struct RwSphere {
    RwV3d center;                /* +0x00 */
    float radius;                /* +0x0c */
} RwSphere;

/* A texture coordinate pair, 8 bytes a vertex (verified: RpGeometryCreate lays out `numTexCoordSets` sets of 8 bytes
 * a vertex, and model_create_mesh_clump fills two floats a vertex). */
typedef struct RwTexCoords {
    float u, v;                  /* +0x00, +0x04 */
} RwTexCoords;

/* RenderWare's surface properties (verified: RpMaterialCreate copies all three from its defaults at +0x0c, +0x10 and
 * +0x14, and model_create_mesh_clump replaces all three on a new material). */
typedef struct RwSurfaceProperties {
    float ambient;               /* +0x00 */
    float specular;              /* +0x04 */
    float diffuse;               /* +0x08 */
} RwSurfaceProperties;

/* A texture as the game reads it (offsets verified from RwTextureCreate, RwTextureSetName, RwTextureSetMaskName and
 * RpMaterialSetTexture; roles inferred where marked). */
typedef struct RwTexture {
    struct RwRaster *raster;     /* +0x00 the raster RwTextureCreate was given (verified) */
    void *dictionary;            /* +0x04 (inferred: RenderWare's public layout; RwTextureDestroy uses it) */
    void *dictionary_link_next;  /* +0x08 (inferred) */
    void *dictionary_link_prev;  /* +0x0c (inferred) */
    char name[32];               /* +0x10 RwTextureSetName clears all 32 bytes (verified) */
    char mask[32];               /* +0x30 RwTextureSetMaskName clears all 32 bytes; a nonzero first byte makes a cut-out (verified) */
    int ref_count;               /* +0x50 1 at creation; RpMaterialSetTexture adds one and RwTextureDestroy takes one (verified) */
    int filter_mode;             /* +0x54 2 = linear; model_create_mesh_clump sets 2, the native texture stream packs it in bits 0-7 (verified use; name inferred) */
    int u_address_mode;          /* +0x58 the u addressing mode, 3 = clamp; the native texture stream packs it in bits 8-11 (verified use; name inferred) */
    int v_address_mode;          /* +0x5c the v addressing mode; the native texture stream packs it in bits 12-15 (verified use; name inferred) */
} RwTexture;

/* A material as the game reads it: what RpMaterialCreate fills (verified offsets; the plugin data follows this
 * part). */
typedef struct RpMaterial {
    RwTexture *texture;          /* +0x00 swapped by RpMaterialSetTexture, which adds to its ref count (verified) */
    RwRGBA color;                /* +0x04 0xffffffff from RpMaterialCreate (verified) */
    void *callback;              /* +0x08 cleared by RpMaterialCreate (inferred) */
    RwSurfaceProperties surfaceProps;   /* +0x0c (verified) */
    unsigned short ref_count;    /* +0x18 1 at creation, added to when the material joins a list (verified) */
    char pad_1a[0x02];           /* +0x1a pads to 0x1c (inferred: RenderWare's public layout) */
} RpMaterial;

/* A geometry triangle: the three vertex indices, then the material list index (8 bytes; verified: RpGeometryCreate
 * strides 8 and writes -1 to the last halfword, RpGeometryTriangleSetVertexIndices writes the three). */
typedef struct RpTriangle {
    unsigned short vertex[3];    /* +0x00 */
    short material;              /* +0x06 */
} RpTriangle;

/* A morph target: 0x1c bytes, the geometry's vertices and normals (verified: RpGeometryAddMorphTargets strides
 * 0x1c and fills these words). */
struct RpGeometry;
typedef struct RpMorphTarget {
    struct RpGeometry *parentGeom;   /* +0x00 the geometry it belongs to (verified) */
    RwSphere boundingSphere;     /* +0x04 filled by rw_vertices_bounding_sphere (verified) */
    RwV3d *verts;                /* +0x14 12 bytes a vertex (verified) */
    RwV3d *normals;              /* +0x18 12 bytes a vertex, cleared by RpGeometryCreate (verified) */
} RpMorphTarget;

typedef struct MeshHeader MeshHeader;
/* The fields of a RenderWare atomic and its geometry the game reads
 * (offsets verified from the loads in anim_find_atomic_by_tag_cb; model.h's
 * ATOMIC_* macros and water_mesh.h's WaterMeshAtomic read more of the same
 * records). */
typedef struct RpGeometry {
    unsigned char type, sub_type, object_flags, private_flags;   /* +0x00 RwObject (verified: RpGeometryCreate) */
    void *parent;                /* +0x04 RwObject parent, cleared (verified) */
    unsigned int flags;          /* +0x08 geometry flags: bit 24 set: model_instance_setup skips the change check; bit 6 passed to the instance (low byte & 0x9f joins its packed word; verified use, roles inferred) */
    unsigned short lock_flags;   /* +0x0c set by RpGeometryLock, cleared by model_instance_setup after it notes them (inferred) */
    char pad_0e[0x02];           /* +0x0e alignment */
    int numTriangles;            /* +0x10 the triangle count (verified: RpGeometryCreate stores its second argument there) */
    int numVertices;             /* +0x14 the vertex count (verified: RpGeometryCreate stores its first argument there) */
    int morph_count;             /* +0x18 how many morph targets (RpGeometryAddMorphTargets stores the count; its low byte joins model_instance_setup's packed word) */
    int numTexCoordSets;         /* +0x1c how many texCoords entries are filled (verified: RpGeometryCreate takes it from the format) */
    unsigned char ***materials;  /* +0x20 the material list's array: the head of RenderWare's RpMaterialList (verified: rw_material_list_get_material loads through it) */
    int numMaterials;            /* +0x24 the list's count (verified: rw_material_list_initialize's list at +0x20 keeps it at +0x24) */
    int material_space;          /* +0x28 the list's allocated room (verified by the same list layout; role inferred) */
    RpTriangle *triangles;       /* +0x2c the triangle array, 8 bytes a triangle (verified: RpGeometryCreate's allocation) */
    RwRGBA *preLitLum;           /* +0x30 the per-vertex prelit colours, 4 bytes a vertex, or 0 (verified: RpGeometryCreate) */
    RwTexCoords *texCoords[8];   /* +0x34 the texture coordinate sets (verified: RpGeometryCreate clears 8 pointers and fills the sets the format names) */
    RwSurfaceProperties surface_props;   /* +0x54 1, 1, 1 from RpGeometryCreate (verified; RenderWare's name, inferred) */
    MeshHeader *mesh;            /* +0x60 the PS2 mesh header (verified: model_instance_setup; role inferred) */
    void *rep_entry;             /* +0x64 the instanced data's resource entry, cleared by RpGeometryCreate (verified
                                  * clear; name inferred: RenderWare's) */
    RpMorphTarget *morphTarget;  /* +0x68 the morph target array, morph_count entries of 0x1c bytes (verified: RpGeometryAddMorphTargets) */
} RpGeometry;

/* A clump as the game reads it: its frame at +0x04 (verified: RpClumpCreate clears it and
 * model_create_mesh_clump stores one). */
typedef struct RpClump {
    unsigned char type;          /* +0x00 RwObject type: 2 = clump (verified: RpClumpCreate) */
    unsigned char sub_type;      /* +0x01 */
    unsigned char flags;         /* +0x02 */
    unsigned char private_flags; /* +0x03 */
    struct RwFrame *frame;       /* +0x04 the clump's frame (verified use) */
    void *atomic_list_next, *atomic_list_prev;   /* +0x08 the atomic list (verified: RpClumpCreate makes it empty;
                                                  * RenderWare's names) */
    void *world_link_next, *world_link_prev;   /* +0x10 cleared (verified) */
    void *callback;              /* +0x18 (verified: RpClumpCreate sets a default) */
} RpClump;
typedef struct RpAtomic {
    unsigned char type;          /* +0x00 RwObject type: 1 = atomic (verified) */
    unsigned char sub_type;      /* +0x01 */
    unsigned char flags;         /* +0x02 render flags (verified use) */
    unsigned char private_flags; /* +0x03 */
    void *frame;                 /* +0x04 (verified: model_instance_setup passes it to RwFrameGetLTM) */
    void *frame_link_next;       /* +0x08 the frame's object list link (inferred: RenderWare's public layout) */
    void *unpacked_vertices;     /* +0x0c the records rwsky_light_pipeline_build_packet unpacks, 36 bytes each (verified use, roles inferred) */
    void *sync;                  /* +0x10 (inferred: RenderWare's public layout) */
    void *rep_entry;             /* +0x14 (inferred) */
    RpGeometry *geometry;        /* +0x18 (verified use) */
    RwSphere bounding_sphere;    /* +0x1c (inferred: RenderWare's public layout) */
    RwSphere world_bounding_sphere;   /* +0x2c (inferred) */
    struct RpClump *clump;       /* +0x3c (inferred) */
    void *clump_link_next, *clump_link_prev;   /* +0x40 (inferred) */
    void (*render)(void *atomic);   /* +0x48 the atomic's own render function (verified: overlay_atomic_render calls it) */
    unsigned int instance_flags; /* +0x4c bit 0: its instance must be checked again; cleared by model_instance_setup (verified use, role inferred) */
    short start_morph_target;    /* +0x50 RpInterpolator.startMorphTarget; a change from the cached value marks the
                                  * instance (verified use; RenderWare's name, inferred) */
    short end_morph_target;      /* +0x52 RpInterpolator.endMorphTarget, checked the same way (verified use; name
                                  * inferred) */
    float morph_time;            /* +0x54 RpInterpolator.time (inferred: RenderWare's public layout) */
    float morph_recip_time;      /* +0x58 RpInterpolator.recipTime; times morph_position is the blend of a multi-morph
                                  * instance (verified use; name inferred) */
    float morph_position;        /* +0x5c RpInterpolator.position (verified use; name inferred) */
    unsigned short render_frame; /* +0x60 (inferred: RenderWare's public layout) */
    unsigned short pad_62;
    void *sector_list_next, *sector_list_prev;   /* +0x64 llWorldSectorsInAtomic (inferred) */
    void *pipeline;              /* +0x6c the atomic's render pipeline (verified: overlay_atomic_render swaps it) */
} RpAtomic;

/* The PS2 mesh header of a geometry (RpGeometry.mesh; verified offsets, roles inferred). */
struct MeshHeader {
    unsigned int flags;          /* +0x00 picks the instance's draw type (model_instance_setup) */
    unsigned short count;        /* +0x04 sizes the instance cache */
    unsigned short serial_num;   /* +0x06 RpMeshHeader.serialNum, the low half of the instance's packed word (inferred:
                                  * RenderWare's public layout) */
    int total_indices;           /* +0x08 (verified: the light pipeline's setup copies the im3d source's count here; name from RenderWare's RpMeshHeader, inferred) */
    int record_offset;           /* +0x0c offset from the header of a record whose +0x18 pointer, plus 12, is the sphere atomic_apply_world_lights uses (verified use, role inferred) */
};

/* A frame animation as anim_update reads it (inferred). */
typedef struct FrameAnim {
    char unknown_00[0x04];       /* +0x00 anim_update does not read it (verified: by name) */
    float duration;              /* +0x04 */
    float time;                  /* +0x08 */
} FrameAnim;

/* RenderWare's RwVideoMode: 0x18 bytes, which the library fills whole
 * (verified: camera_set_view_window reads the width, height and flags from +0, +4, +0xc). */
typedef struct RwVideoMode { int width, height, depth, flags, refresh_rate, format; } RwVideoMode;
/* A raster's size (verified use: +0xc and +0x10 in camera_set_view_window). */
typedef struct RwRaster { struct RwRaster *parent;        /* +0x00 (inferred: RenderWare's public layout) */
 unsigned char *pixels;          /* +0x04 cpPixels (inferred) */
 unsigned char *palette;         /* +0x08 (inferred) */int width, height; } RwRaster;
/* A camera's view window: half-width and half-height tangents (inferred). */
typedef struct RwV2d { float x, y; } RwV2d;

/* RenderWare functions the model code calls (names from the export). */
RwMatrix *RwFrameGetLTM(void *frame);                                      /* 0x243668: the frame's world matrix */
RwMatrix *RwMatrixUpdate(RwMatrix *m);                                     /* 0x23d1a8: clears bits 16 and 17 of the flags word at m+0xc and returns m (verified: disassembly) */
void *RwFrameTransform(void *frame, RwMatrix *m, int combine);             /* 0x2431f0: returns the frame (verified: disassembly) */
void *RwFrameLoadIdentity(void *frame);                                  /* 0x243278 (the frame; its use in model_box_from_atomics, return unread) */
void *RpGeometryLock(void *geometry, int mode);                            /* 0x21ef40: the geometry, 0 on failure (verified: sway_apply_to_mesh, automap_paint test it) */
void *RpGeometryUnlock(void *geometry);                                    /* 0x21dec0: returns the geometry; sway_apply_to_mesh stores it (into a dead slot, verified r166), other callers drop it */
int rw_frame_get_root_dirty_flags(void *frame);                            /* 0x243828: the low two flag bits of the frame's root (frame +0xa0; byte 3 of it); the game calls it and drops the result (matching run) */
void RpGeometryDestroy(void *geometry);                                    /* 0x21efd8 (result unused; iris_door_release) */
void RpMaterialDestroy(void *material);                                    /* 0x21fa20 (result unused; iris_door_release) */
/* Batch 43 of the matching run (model_create_mesh_clump; addresses from the export, roles inferred from RenderWare's API). */
void *RpMaterialCreate(void);                                              /* 0x21f970 */
void *RpGeometryCreate(int vertex_count, int triangle_count, unsigned int flags);   /* 0x21dfd8: 0 on failure */
void *RpGeometryTriangleSetVertexIndices(void *geometry, void *triangle, unsigned int a, unsigned int b, unsigned int c);   /* 0x21ee18 */
void RpGeometryTriangleSetMaterial(void *geometry, void *triangle, void *material);   /* 0x21ee30: declared as returning nothing (verified by the words of its one caller, model_create_mesh_clump) */
void *rw_vertices_bounding_sphere(void *morph_target, void *sphere);       /* 0x21db30: the export's name; fills *sphere (centre, radius) from the morph target's vertices (inferred) */
void *RpClumpCreate(void);                                                 /* 0x21d468 */
void *RpAtomicCreate(void);                                                /* 0x21c380 */
void RpAtomicSetFrame(void *atomic, void *frame);                          /* 0x21d2a8 */
void RpAtomicSetGeometry(void *atomic, void *geometry, int flags);         /* 0x21d720 */
void *RpClumpAddAtomic(void *clump, void *atomic);                         /* 0x21d368 */
void *RpMaterialSetTexture(void *material, void *texture);                    /* 0x21faa0: returns the material, or 0 on failure (inferred; model_share_texture tests it) */
void *RpGeometryForAllMaterials(void *geometry, void *callback, void *data);   /* 0x21eeb8: calls callback(material, data) for each material (verified use: model_for_each_material) */
void *RwV3dTransformPoints(RwV3d *out, RwV3d *in, int count, void *matrix);   /* 0x23f470 */
RwBBox *RwBBoxInitialize(RwBBox *box, RwV3d *point);                       /* 0x23fa90 */
RwBBox *RwBBoxAddPoint(RwBBox *box, RwV3d *point);                         /* 0x23fac8 */
void RpWorldForAllMaterials(void *world, void *callback, void *data);       /* 0x224430 */
void rw_sky2_sector_add_light_to_vu_buffer(void *light, RwMatrix *inverse, float scale, float inverse_scale, void *sphere);   /* 0x233c80 (the argument order is the order of the call's moves: inverse, scale, inverse_scale, then the sphere in the jal's delay slot) */
void RpClumpForAllAtomics(void *clump, void *callback, void *data);        /* 0x21d230: every caller ignores the result (RenderWare returns the clump) */
void *RpClumpStreamRead(void *stream);                                         /* 0x21c598: the clump read from the stream (inferred; model_group_load) */
void *RpClumpClone(void *clump);                                           /* 0x21c490 */
void RtAnimAnimationDestroy(void *animation);                              /* 0x216b18: frees an RtAnim animation (result unused by clip_table_free_group; inferred) */
void *RpClumpDestroy(void *clump);
void *RwStreamOpen(int type, int access, void *data);                      /* 0x23e958: type 3 is a memory stream over data (a LevelChunk, or a file buffer); access 1 reads (inferred from anim_clip_register) */
int RwStreamClose(void *stream, void *data);                               /* 0x23ea00 (inferred) */
int RwStreamFindChunk(void *stream, int type, int *length, int *version);   /* 0x23b048: the nonzero result is stored by anim_clip_register as the entry's size (inferred) */
void *RtAnimAnimationStreamRead(void *stream);                             /* 0x216420: reads an RtAnim animation (inferred) */                                         /* 0x21d398 */
void *RpWorldAddClump(void *world, void *clump);                           /* 0x225628 */
void *RpWorldRemoveClump(void *world, void *clump);                        /* 0x2256f8 */
void *RpWorldForAllClumps(void *world, void *(*callback)(void *clump, void *data), void *data);   /* 0x2243a8: calls callback on each clump of the world until it returns 0 (inferred from section_remove_clumps) */
void *RpSkinGeometryGetSkin(void *geometry);   /* 0x1f2d88 */
void *rw_skin_atomic_set_pipeline_wrapper(void *atomic, int a1);          /* 0x1f2e18 */
void *rw_frame_hanim_hierarchy(void *frame);                               /* 0x2168b0: the frame's HAnim hierarchy, 0 none (inferred) */
void *RpGeometryGetUserDataArray(void *frame, int index);               /* 0x1f6aa8: really the frame's user data (verified by use) */
void RpHAnimHierarchyUpdateMatrices(void *hierarchy);            /* 0x215e00 */
int RpUserDataArrayGetNumElements(void *array);                         /* 0x1f6b20 */
void RtQuatConvertFromMatrix(float *quat, void *matrix);                                           /* 0x26e4d0 */
void RtQuatRotate(float *quat, float *axis, float angle, int combine);   /* 0x26e0b8 */
int RwBBoxContainsPoint(void *box, RwV3d *point);
void RwCameraSetFarClipPlane(void *camera, float distance);
void RwCameraSetNearClipPlane(void *camera, float distance);
int RwEngineGetCurrentVideoMode(void);
void RwEngineGetVideoModeInfo(RwVideoMode *info, int mode);           /* fills *info for the mode (verified use: camera_set_view_window) */
void RwCameraSetViewWindow(void *camera, RwV2d *window);              /* args verified from the call */
void *RwFrameForAllChildren(void *frame, void *callback, void *data);  /* 0x2433f8: calls callback(child, data) for each child frame (verified use) */
/* The frame-animation and user-data functions (names from the export;
 * argument lists inferred from the calls unless noted). */
int rw_userdata_count_arrays_with_data(void *frame);                  /* 0x1f6ad8 */
const char *rw_userdata_array_get_word(void *array, int index);       /* 0x1f6b38: the string element (inferred) */
int rw_frameanim_frame_get_id(void *frame);                           /* 0x219f78 */
const char *rw_frameanim_get_name(void *frame);                       /* 0x219a40 */
const char *rw_frameanim_track_get_name(void *obj);                   /* 0x219e18 */
int rw_frameanim_start_named(void *clump, const char *name, float time, int loop, int a3);   /* 0x219708: returns success (inferred; anim_bind_clip_hierarchy uses it, anim_clip_end_cb drops it) */
void rw_frameanim_stop_named(void *obj, const char *name);            /* 0x2198a8 */
void *rw_frameanim_update_clump(void *clump, float dt);               /* 0x219a48 (returns a value: verified, anim_update keeps v0 free of its next load) */
void *rw_frameanim_for_each_animation(void *clump, void *callback, void *data);  /* 0x219970 (returns a value: the same) */
void rw_frameanim_frame_for_each_track(void *frame, void *callback, void *data);   /* 0x219c18 */
void rw_frameanim_attach_animation(void *target, const char *name, void *callback, void *data);   /* 0x218fc8 */
void rw_frameanim_detach_animation(void *obj, const char *name);      /* 0x219268 */
void *rw_frameanim_frame_find_rotation_track(void *frame, const char *name);      /* 0x219b90 */
void *rw_frameanim_frame_find_translation_track(void *frame, const char *name);   /* 0x219b00 */
void rw_frameanim_track_set_rotation_key(void *track, int index, void *quat);     /* 0x219e80 */
void *rw_frameanim_track_get_rotation_key(void *track, int index);                /* 0x219f20 */
void rw_frameanim_track_set_translation_key(void *track, int index, void *position);   /* 0x219e20 */
void *rw_frameanim_track_get_translation_key(void *track, int index);             /* 0x219ee0 */
void RwFrameForAllObjects(void *frame, void *callback, void *data);     /* 0x2430e8 */
RwMatrix *RwMatrixInvert(RwMatrix *inverse, RwMatrix *matrix);   /* returns inverse (RenderWare) */
void RwMatrixMultiply(RwMatrix *dst, void *a, void *b);      /* 0x23d018: args inferred */
void RwV3dTransformVectors(RwV3d *out, RwV3d *in, int count, RwMatrix *matrix);

/* The block RxPipelineExecute is given (at +0xc), which rw_im3d_get_stash
 * hands out (offsets verified from the stores in shadow_blend_projected and
 * particle_pipeline_submit; roles inferred). */
typedef struct PipelineStash {
    unsigned short count;        /* +0x00 vertex count */
    char pad_02[0x02];           /* +0x02 alignment */
    void *vertices;              /* +0x04 */
    int stride;                  /* +0x08 bytes per vertex (12 for shadows, 8 for particles; inferred) */
    int flags;                   /* +0x0c cleared; the stash RxPipelineExecute is given starts here (verified: use;
                                  * name inferred: rwIm3DPool's flags) */
    RwMatrix *matrix;            /* +0x10 the transform */
    unsigned int index_count;    /* +0x14 shadow_blend_projected sets it to the count; particle_pipeline_submit leaves it (open) */
    char unknown_18[0x14];       /* +0x18 the callers do not write it (verified: by name) */
    void *pipeline;              /* +0x2c */
    int primitive;               /* +0x30 3 (open) */
    int unknown_34;              /* +0x34 cleared before the pipeline runs; meaning open (verified: stored) */
    unsigned int count_38;       /* +0x38 */
} PipelineStash;

/* RenderWare's render-state codes, under RenderWare 3's own names and numbers. All verified: RW 3.5's
 * rwplcore.h has the same enum, and the PS2 Sky2 driver's rwsky_render_state_set (0x24d1e8) takes one case
 * per code and does that state's GS work. */
#define rwRENDERSTATETEXTURERASTER 1        /* the raster a draw is textured with */
#define rwRENDERSTATETEXTUREADDRESS 2       /* an RwTextureAddressMode, for u and v */
#define rwRENDERSTATETEXTUREADDRESSU 3      /* an RwTextureAddressMode, for u alone */
#define rwRENDERSTATETEXTUREADDRESSV 4      /* an RwTextureAddressMode, for v alone */
#define rwRENDERSTATETEXTUREPERSPECTIVE 5   /* perspective-correct texturing on/off */
#define rwRENDERSTATEZTESTENABLE 6          /* depth test on/off */
#define rwRENDERSTATESHADEMODE 7            /* an RwShadeMode */
#define rwRENDERSTATEZWRITEENABLE 8         /* depth write on/off */
#define rwRENDERSTATETEXTUREFILTER 9        /* an RwTextureFilterMode */
#define rwRENDERSTATESRCBLEND 10            /* an RwBlendFunction for the source pixel */
#define rwRENDERSTATEDESTBLEND 11           /* an RwBlendFunction for the destination pixel */
#define rwRENDERSTATEVERTEXALPHAENABLE 12   /* vertex alpha blending on/off */
#define rwRENDERSTATEFOGENABLE 14           /* fog on/off */
#define rwRENDERSTATEFOGCOLOR 15            /* the packed fog colour */
#define rwRENDERSTATEFOGTYPE 16             /* an RwFogType; the PS2 driver takes linear only */
#define rwRENDERSTATECULLMODE 20            /* an RwCullMode */

/* The values of the enum states above, also RenderWare 3's names and numbers. Each verified: RW 3.5's
 * rwplcore.h has the same enum values, and the driver's own value checks take cull 1 and 2, filter 1 to 6,
 * blend 1 to 8, texture address 1 and 3, shade mode 1 and 2, and fog type 1. */
#define rwTEXTUREADDRESSWRAP 1              /* repeat the texture */
#define rwTEXTUREADDRESSCLAMP 3             /* clamp to the edges */
#define rwSHADEMODEFLAT 1                   /* one colour per triangle */
#define rwSHADEMODEGOURAUD 2                /* the vertex colours interpolated */
#define rwFILTERNEAREST 1                   /* point sampling */
#define rwFILTERLINEAR 2                    /* bilinear sampling */
#define rwBLENDZERO 1                       /* the term is dropped */
#define rwBLENDONE 2                        /* the term is kept whole */
#define rwBLENDSRCALPHA 5                   /* scaled by the source pixel's alpha */
#define rwBLENDINVSRCALPHA 6                /* scaled by one minus the source pixel's alpha */
#define rwCULLMODECULLNONE 1                /* draw both faces */
#define rwCULLMODECULLBACK 2                /* drop back faces */
#define rwFOGTYPELINEAR 1                   /* linear fog */

/* The draw pass: render states, immediate mode, cameras and the PS2 pipeline
 * (names from the export; argument lists inferred from the calls). */
int RwRenderStateGet(int state, void *value);                  /* 0x23b820: stores the state's value at *value */
int RwRenderStateSet(int state, int value);                    /* 0x23b848 */
/* The screen capture (one record, inferred: capture_get_raster's load stays out of its return's delay slot, as a small
 * record's second field does). */
typedef struct ScreenCapture {
    void *camera;                /* +0x00 (verified: capture_create stores it, capture_destroy clears it) */
    void *raster;                /* +0x04 what capture_get_raster returns (verified) */
} ScreenCapture;
extern ScreenCapture screen_capture AT(0x410100);
int capture_create(int a0, int a1, int a2);                                                         /* 0x18a8f8: makes the capture raster (a0..a2 are RwRasterCreate's first three arguments, passed on untouched; inferred), frame and camera; 0 on success, 1 on failure (verified) */
void capture_destroy(void);                                    /* 0x18a9e0 */
void capture_begin(void *camera);                              /* 0x18a868: with a capture raster, binds it as the render state, locks it and has the view's frame copied into it (verified from the words) */
void capture_end(void);                                        /* 0x18a8c8: with a capture raster, unlocks it (verified from the words) */
void capture_copy_framebuffer(void *raster, void *frame_raster);   /* 0x18aa30: builds the GS DMA packet that copies the frame buffer into the raster (the port's note; both are rasters: their +0xc and +0x10 are read with fields) */

/* The draw pass's two GS state sets, at 0x3e17d0 (verified: capture_copy_framebuffer reads every field named here;
 * it picks the pair by draw_colour_flag's bit 0, and the flag picks a's 64-bit word with b's offsets, and b's word
 * with a's offsets). What writes them is open. */
typedef struct DrawGsState {
    char unknown_00[0x60];            /* +0x00 the two display environments and the first GIF tag (inferred: Sony's
                                       * sceGsDBuffDc, whose draw environments sit at +0x60 and +0x1d0) */
    unsigned long long frame_a;       /* +0x60 (0x3e1830) the first set's GS FRAME register: its FBP, FBW and PSM build TEX0 (verified) */
    char unknown_68[0x18];            /* +0x68 FRAME_1's address word, ZBUF_1 and its address (inferred: sceGsDrawEnv1) */
    unsigned short offset_x_a;        /* +0x80 (0x3e1850): XYOFFSET's x and the sprite's first x (verified use) */
    char pad_82[0x02];                /* +0x82 unused bits 16-31 of XYOFFSET_1 (inferred: the GS register) */
    unsigned short offset_y_a;        /* +0x84 (0x3e1854): XYOFFSET's y and the sprite's first y (verified use) */
    char unknown_86[0x0a];            /* +0x86 the rest of XYOFFSET_1 and its address word (inferred: sceGsDrawEnv1) */
    unsigned long long scissor_a;     /* +0x90 (0x3e1860) a GS SCISSOR value, uploaded to SCISSOR_2 when bit 0 of
                                       * draw_colour_flag is clear (verified: fx_static_node_render) */
    char unknown_98[0x138];           /* +0x98 the rest of the first draw environments, the clear and the second GIF
                                       * tag (inferred: sceGsDBuffDc) */
    unsigned long long frame_b;       /* +0x1d0 (0x3e19a0) the second set's FRAME register (verified) */
    char unknown_1d8[0x18];           /* +0x1d8 the second set's FRAME address, ZBUF and its address (inferred) */
    unsigned short offset_x_b;        /* +0x1f0 (0x3e19c0) (verified use) */
    char pad_1f2[0x02];               /* +0x1f2 unused bits of the second XYOFFSET (inferred) */
    unsigned short offset_y_b;        /* +0x1f4 (0x3e19c4) (verified use) */
    char unknown_1f6[0x0a];           /* +0x1f6 the rest of the second XYOFFSET and its address word (inferred) */
    unsigned long long scissor_b;     /* +0x200 (0x3e19d0) the second set's SCISSOR value, used when the bit is set (verified) */
} DrawGsState;
extern DrawGsState draw_gs_state AT(0x3e17d0);

/* A RenderWare world (RpWorld) as the game reads it: only its bounding box is known, sup then inf at +0x50
 * (verified: fx_assign_nearest_lights_to_bounds reads both corners there; the rest of the record is open). */
typedef struct RpWorld {
    char unknown_00[0x50];       /* +0x00 RenderWare's world header up to its bounding box; the game reads none of it
                                  * through this view (verified) */
    RwBBox bounding_box;         /* +0x50 */
} RpWorld;

void *RpWorldForAllWorldSectors(void *world, void *callback, void *data);   /* 0x224578: calls callback(sector, data) on each sector of the world's tree until it returns 0 (inferred) */
void *RpWorldSectorForAllMeshes(void *sector, void *callback, void *data);   /* 0x223158: calls callback(sector, mesh_header, data) for each mesh of the sector (inferred) */
void *RpWorldRender(void *world);   /* 0x224618: draws the world and returns it (verified: v0 is the argument) */
void *RwCameraCreate(void);
void *RwCameraDestroy(void *camera);
void *RpAtomicInstance(void *atomic);   /* builds the atomic's draw data (verified use: actor_atomic_preinstance_cb; result unused) */
void *RwRasterDestroy(void *raster);
/* RenderWare's image, the fields mpps_load fills (offsets verified from its stores). */
typedef struct RwImage {
    int flags, width, height, depth;   /* +0x00 (inferred: RenderWare's public RwImage) */
    int stride;                  /* +0x10 bytes a row: width x depth / 8 */
    unsigned char *pixels;       /* +0x14 */
    unsigned char *palette;      /* +0x18 */
} RwImage;
RwImage *RwImageCreate(int width, int height, int depth);   /* 0x244f58 */
void *RwImageDestroy(RwImage *image);                       /* 0x244ff0 */
void *RwRasterSetFromImage(void *raster, RwImage *image);   /* 0x2456a8 */
void *RwRasterLockPalette(void *raster, int mode);          /* 0x245be8 */
void *RwRasterUnlockPalette(void *raster);                  /* 0x245c20 */
int capture_get_raster(void);                                  /* 0x18a8e8: the word at 0x410104, the screen capture's raster (verified: its definition; the name is the export's) */
int RwIm2DRenderIndexedPrimitive(int primitive, void *vertices, int count, void *indices, int index_count);   /* 0x23b8f8 */
/* A RenderWare immediate-mode 2D vertex: 0x40 bytes (verified from letterbox_draw's and screen_line_draw's stores:
 * position, the near screen z, the reciprocal depth and four float colour channels). */
typedef struct RwIm2DVertex {
    float x, y;                  /* +0x00 screen position in pixels */
    float z;                     /* +0x08 RwIm2DGetNearScreenZ() */
    float camera_z;              /* +0x0c the camera-space depth; the blur sets the near plane (inferred: RenderWare's
                                  * PS2 2D vertex) */
    float u, v;                  /* +0x10 texture coordinates (unused by the letterbox and the line) */
    float rhw;                   /* +0x18 reciprocal depth, 1 / the camera's near distance (+0x80) */
    float pad_1c;                /* +0x1c pads before the colour (inferred: RenderWare's PS2 2D vertex) */
    float colour[4];             /* +0x20 red, green, blue, alpha as 0..255 floats */
    char unknown_30[0x10];       /* +0x30 16 bytes no game code writes (verified: by name) */
} RwIm2DVertex;
int RwIm2DRenderPrimitive(int primitive, void *vertices, int count);   /* 0x23b8d0 */
int RwIm2DRenderLine(void *vertices, int count, int first, int second);   /* 0x23b8a0: a line between two of the vertices */
float RwIm2DGetFarScreenZ(void);                               /* 0x23b810 */
float RwIm2DGetNearScreenZ(void);                              /* 0x23b800: the engine's near screen Z (0x3dd018; the port's notes) */
int RwCameraBeginUpdate(void *camera);                         /* 0x241d20: 0 when it fails */
void *RwCameraEndUpdate(void *camera);                         /* 0x241d40 */
void *RwCameraShowRaster(void *camera, void *dev, unsigned int flags);   /* 0x241d98: shows the camera's raster (RwRasterShowRaster gets the camera's +0x60 raster, dev and flags) */
void *RwCameraClear(void *camera, void *colour, int flags);    /* 0x241d60 */
int RwCameraFrustumTestSphere(void *camera, RwSphere *sphere);   /* 0x2421f8: nonzero when the sphere is inside the camera's frustum (the export's name; camera_sphere_visible is its one game caller) */
void *RwFrameUpdateObjects(void *frame);                       /* 0x2436a8 */
void *RpClumpRender(void *clump);                              /* 0x21d2e0 */
RwMatrix *RwMatrixTranslate(RwMatrix *m, RwV3d *translation, int combine);   /* 0x23cb70 */
RwMatrix *RwMatrixCreate(void);                                /* 0x23cf90 */
RwMatrix *RwMatrixRotate(RwMatrix *m, RwV3d *axis, float degrees, int combine);   /* 0x23d0b8 */
int RwMatrixDestroy(RwMatrix *m);                              /* 0x23cf58 */
PipelineStash *rw_im3d_get_stash(void);                        /* 0x2605c0: the immediate-mode 3D stash (open) */
int RxPipelineExecute(void *pipeline, void *data, int flags);   /* 0x268368 */
extern int true_ts_clipper AT(0x410fe4);                       /* the same for the ts clipper (inferred from bolt_node_write_draw_params, which tests both)  */
extern int true_tl_clipper AT(0x410fe8);                       /* the clipper rwsky_select_true_tl_clipper last selected (inferred: callers restore it) */
void rwsky_select_true_tl_clipper(int selected);               /* 0x255878 */
int rwsky_get_true_tl_clipper(void);                           /* 0x255888: the selected value (inferred from bolts_draw, which hands it back) */
int rwsky_get_true_ts_clipper(void);                           /* 0x255870 */
void rwsky_select_true_ts_clipper(int selected);               /* 0x255860 */
void *rwsky_dma_open_packet(unsigned int flags, int offset);   /* 0x24adb8 (open) */
void rw_sky2_texcache_select_raster(void *raster, int a1);     /* 0x25f068 */
void rw_sky2_texcache_ensure_resident(void *texture);          /* 0x25f938: makes the texture's rasters resident (the argument is a texture: its +0x20 is read) */
void rw_sky2_raster_set_tex_words(void *raster, unsigned int word_0, unsigned int word_1);   /* 0x25fa18: the raster's plugin words at +0xc and +8, set (verified: the pair of rw_sky2_raster_get_tex_words) */
void rw_sky2_texcache_upload_image(int a0, int a1, void *image, int a3, int a4, int a5, int a6, int a7);   /* 0x25fa50 (eight register arguments; roles open: decal_draw passes 16, 16, the image, 0, 1, 16, the format field of the raster's word, 16) */
void *rw_sky2_raster_get_tex_words(void *raster, unsigned int *word_0, unsigned int *word_1);   /* 0x25fa30: the raster's plugin words at +0xc and +8; returns the raster (verified from its code) */
void rwsky_dma_reclaim_completed(void);                        /* 0x24afe8: frees the DMA queue entries the hardware has finished with, releasing their packet blocks and buffers (inferred from its code) */
void rwsky_dma_wait_frame_pacing(void);                        /* 0x24d058: spins, kicking the DMA queue, until the queued frames are within one of the displayed frame counter (inferred from its code) */
int RwFrameSyncDirty(void);                                    /* 0x245ed0: resyncs every frame hierarchy in the dirty list and empties it; returns 1 (verified from its words) */

/* A RenderWare frame: its modelling matrix at +0x10 and world matrix at
 * +0x50 (verified: shadow_camera_look_along, shadow_camera_set_origin). */
typedef struct RwFrame {
    unsigned char type, sub_type, flags, private_flags;   /* +0x00 RwObject (inferred: RenderWare's public layout) */
    struct RwFrame *parent;      /* +0x04 (inferred) */
    void *dirty_link_next, *dirty_link_prev;   /* +0x08 inDirtyListLink (inferred) */
    RwMatrix modelling;          /* +0x10 */
    RwMatrix ltm;                /* +0x50 */
} RwFrame;

/* A RenderWare camera as the shadow code reads it. */
typedef struct RwCamera {
    unsigned char type, sub_type, flags, private_flags;   /* +0x00 RwObject (inferred: RenderWare's public layout) */
    RwFrame *frame;              /* +0x04 the camera's frame (verified: shadow_camera_set_origin) */
    void *frame_link_next, *frame_link_prev;   /* +0x08 (inferred: RenderWare's public RwCamera) */
    void *sync;                  /* +0x10 (inferred) */
    int projection;              /* +0x14 (inferred; RwCameraSetProjection's) */
    void *begin_update, *end_update;   /* +0x18 (inferred) */
    RwMatrix view_matrix;        /* +0x20 (verified: automap_label_draw copies it whole to transform a point)  */
    void *raster;                /* +0x60 the raster it draws into (verified: the blur passes set it) */
    int depth_raster;            /* +0x64 the depth raster / z-buffer; 0 none (verified: camera_create_view,
                                  * ui_camera_begin, shadow_camera_create) */
    float view_window_x;         /* +0x68 (inferred: RwCameraSetViewWindow's first value) */
    float view_window_y;         /* +0x6c RwCameraSetViewWindow's second value (verified: it stores the pair at +0x68, then their reciprocals at +0x70, +0x74) */
    float recip_view_window_x, recip_view_window_y;   /* +0x70 (verified: RwCameraSetViewWindow stores the reciprocals,
                                                       * per view_window_y's note) */
    float view_offset_x, view_offset_y;   /* +0x78 (inferred: RenderWare's public layout) */
    float near_plane;            /* +0x80 (verified: level.h) */
    float far_plane;             /* +0x84 (inferred: the shadow camera sets it to twice the range) */
} RwCamera;


/* The overlay pass's RenderWare calls (ui_camera_begin, hud_end; arguments verified from the calls). */
typedef struct RwRGBAReal { float red, green, blue, alpha; } RwRGBAReal;   /* 16 bytes; RwRGBA is above the geometry */
RwRGBA colour_modulate_rgba(RwRGBA colour, RwRGBA tint);   /* 0x189cc8: each channel scaled colour * tint / 255 and packed back into a colour (verified from its words) */
typedef struct RwBBoxBounds { RwV3d sup; RwV3d inf; } RwBBoxBounds;       /* a world's bounds as RpWorldCreate reads them */
void *RwRasterCreate(int width, int height, int depth, int type);
void *RwRasterSubRaster(void *sub, void *raster, void *rect);
void *RwCameraSetViewOffset(void *camera, RwV2d *offset);
void *RwCameraSetProjection(void *camera, int projection);   /* 0x241ed8 (2: parallel; inferred from shadow_camera_create) */
void *RpWorldCreate(RwBBoxBounds *bounds);
void *RpWorldAddCamera(void *world, void *camera);
void *RpWorldRemoveCamera(void *world, void *camera);
int RpWorldDestroy(void *world);
void rw_sky2_texcache_lock_raster(void *raster, int a1);   /* the PS2 driver's raster lock (inferred) */

void *RpGeometryForAllMeshes(void *geometry, void *callback, void *data);   /* 0x21ef90: calls callback(mesh, 0 [open], data) for each mesh (verified use: automap_load_floor_geometry) */

/* ---- immediate-mode lines (arguments inferred from debug_draw_cube's calls) ---- */
/* One immediate-mode vertex, 0x24 bytes. Only the position and the colour bytes are written by debug_draw_cube. */
typedef struct Im3DVertex {
    RwV3d position;              /* +0x00 (verified) */
    unsigned char colour[4];     /* +0x0c blue, green, red, alpha: debug_draw_cube stores its colour's bytes 2, 1, 0, 3 (verified) */
    RwV3d normal;                /* +0x10 the vertex normal (batch w21: the BSP queue copies a corner's normal here; the debug draws leave it) */
    float u;                     /* +0x1c (batch w21, verified: the BSP queue copies a corner's u) */
    float v;                     /* +0x20 (batch w21, verified) */
} Im3DVertex;
void *rw_im3d_transform(Im3DVertex *vertices, int count, void *matrix, int flags);   /* 0x2605d8: nonzero when the vertices are accepted (verified: debug_draw_cube tests it) */
int rw_im3d_render_lines(int primitive, short *indices, int count);                  /* 0x25faa8: primitive 1 is a line list (inferred) */
int RwIm3DEnd(void);                                                                  /* 0x260680 */
int RwIm3DRenderPrimitive(int primitive);                                             /* 0x25fc18 (primitive 5 is a triangle strip in ring_fx_draw_quads; result unused there) */
void *RwIm3DSetRenderPipeline(void *pipeline, int type);                             /* 0x25fd88: installs the pipeline for types 1-6, returns the type's previous pipeline (verified: the type's switch and its shared exit) */
void *rwsky_get_default_pipeline_for_type(int type);                                 /* 0x22ad00: the library's pipeline for the type (inferred: fx_light_pipeline_restore_default hands the word back to RwIm3DSetRenderPipeline) */

/* The immediate-mode 3D queue fx_im3d_queue_triangle_list fills and fx_im3d_flush submits (verified: both functions'
 * words use these; the roles are inferred). The vertices are 36 bytes each at 0x331610, and the queue holds fewer than
 * 199 of them: it flushes when the count reaches 197 (verified in fx_im3d_queue_triangle_list). */
typedef struct FxIm3dRaster {    /* the render states the queued vertices were filled for (offsets verified from fx_im3d_flush; roles open) */
    int texture;                 /* +0x00 the texture's raster, for rwRENDERSTATETEXTURERASTER (inferred) */
    void *dictionary, *dictionary_link_next, *dictionary_link_prev;   /* +0x04 as RwTexture (inferred) */
    char name[32];               /* +0x10 RwTexture.name (inferred) */
    char mask[32];               /* +0x30 RwTexture.mask */
    int ref_count;               /* +0x50 RwTexture.ref_count */
    int filter_mode;             /* +0x54 RwTexture.filter_mode */
    int state_58;                /* +0x58 the value for rwRENDERSTATETEXTUREADDRESSU (open) */
    int state_5c;                /* +0x5c the value for rwRENDERSTATETEXTUREADDRESSV (open) */
} FxIm3dRaster;
typedef struct FxIm3dSource {
    FxIm3dRaster *raster;        /* +0x00 what the queue is drawn with; 0 means fx_im3d_flush draws nothing (verified) */
    RwRGBA colour;               /* +0x04 the tint each queued corner's colour is modulated with (verified: fx_im3d_queue_triangle_list reads it) */
} FxIm3dSource;
extern Im3DVertex fx_im3d_vertices[] AT_ABS(0x331610);          /* the queue's vertices (size open: fewer than 199 are used) */
extern int fx_im3d_vertex_count AT(0x4100f8);                   /* how many of them the queue holds (verified) */
extern FxIm3dSource *fx_im3d_source AT(0x4100fc);               /* what the queue was filled for; a change flushes it (verified use, role inferred) */
void fx_im3d_flush(void);                                       /* 0x189dc8: draws the queued triangle list and clears the queue (verified) */


/* ---- the raster fields text_draw_glyph reads (offsets verified from its disassembly, roles inferred) ---- */
typedef struct RwRasterInfo {
    void *parent;                /* +0x00 RwRaster (inferred: RenderWare's public layout) */
    unsigned char *pixels;       /* +0x04 */
    unsigned char *palette;      /* +0x08 */
    int width;                   /* +0x0c in pixels */
    int height;                  /* +0x10 */
    int depth;                   /* +0x14 bits per pixel (inferred: RenderWare's public RwRaster) */
    int stride;                  /* +0x18 bytes per row */
    short offset_x, offset_y;    /* +0x1c RwRaster nOffsetX/Y (inferred) */
    unsigned char type, flags, private_flags;   /* +0x20 cType, cFlags, privateFlags (inferred) */
    unsigned char format_high;   /* +0x23 holds bits 8-11 of the pixel format (0x100 16-bit, 0x500 32-bit, 0x600 24-bit) */
} RwRasterInfo;
unsigned char *RwRasterLock(void *raster, int level, int mode);   /* 0x245b68: the raster's pixels; mode 1 write, 2 read (inferred) */
void *RwRasterUnlock(void *raster);                               /* 0x245ba8 */

void RxPipelineDestroy(void *pipeline);   /* 0x2682a0 */

/* The pipeline builders' calls (args from the disassembly; verified shapes, roles inferred). */
typedef struct RxNodeDefinition { const char *name; /* +0x00 (verified: the builders pass it to RxPipelineFindNodeByName) */ } RxNodeDefinition;
void *RxPipelineCreate(void);   /* 0x268218 */
void *RxPipelineLock(void *pipeline);   /* 0x269d68: the locked pipeline */
RxNodeDefinition *RxNodeDefinitionGetPS2All(void);   /* 0x22c0b8 */
RxNodeDefinition *rw_ps2all_get_allmat_csl_name(void);   /* 0x2376b0 */
void *RxLockedPipeAddFragment(void *locked, int position, RxNodeDefinition *definition, int end);   /* 0x269ef0 */
void *RxPipelineFindNodeByName(void *pipeline, const char *name, int a2, int a3);   /* 0x26a4e8 */
void *RxLockedPipeUnlock(void *locked);   /* 0x269718: the pipeline */
void RxPipelineNodePS2AllSetCallBack(void *node, int which, void *callback);   /* 0x22c0c8 */
void rwsky_ps2_all_set_inner_pipeline(void *node, void *inner);   /* 0x22c110 */
void rw_sky2_pipeline_node_begin_instance(void);   /* 0x235fc8 (used as a callback address) */
/* A PS2 pipeline cluster definition (16 bytes; the layout of the words is from the disassembly, roles open): the library's PS2 clusters
 * are copied and their flags word (+0x08) changed by the bolt node builder. */
typedef struct Ps2ClusterDef {
    const char *name;            /* +0x00 the cluster's .csl name (verified: the data holds a pointer to "PS2rgba.csl" etc.) */
    int default_stride;          /* +0x04 RxClusterDefinition.defaultStride (inferred: RenderWare's public layout) */
    unsigned int flags;          /* +0x08 (verified: bolt_render_node_create masks and ors it) */
    void *attribute_set;         /* +0x0c RxClusterDefinition.attributeSet (inferred: RenderWare's public layout) */
} Ps2ClusterDef;
extern Ps2ClusterDef rw_ps2_cluster_rgba AT(0x3dce70);    /* the library's PS2rgba.csl cluster */
extern Ps2ClusterDef rw_ps2_cluster_user1 AT(0x3dce90);
extern Ps2ClusterDef rw_ps2_cluster_user2 AT(0x3dcea0);
extern Ps2ClusterDef rw_ps2_cluster_user3 AT(0x3dceb0);
extern Ps2ClusterDef rw_ps2_cluster_user4 AT(0x3dcec0);
extern Ps2ClusterDef rw_ps2_cluster_xyz AT(0x3dce40);      /* the library's PS2xyz.csl cluster (verified: world_matpipe_build) */
extern Ps2ClusterDef rw_ps2_cluster_uv AT(0x3dce50);       /* PS2uv.csl */
extern Ps2ClusterDef rw_ps2_cluster_normal AT(0x3dce80);   /* PS2normal.csl */
RxNodeDefinition *RxNodeDefinitionGetPS2Manager(int a0);   /* 0x22d368 */
void rwsky_ps2_manager_set_vu1_code_array(void *node, Ps2ClusterDef *code, int slot);   /* 0x22d3f0 (the second argument is a cluster definition here; role open) */
void RxPipelineNodePS2ManagerSetVUBufferSizes(void *node, int a1, int a2, int a3);   /* 0x22d3c8 */
void rwsky_ps2_manager_set_private_word0(void *node, int value);   /* 0x22d720 */
void rw_sky2_pipeline_set_private_value_0x318(void *node, void *value);   /* 0x22d9e0 */
void rwsky_ps2_manager_set_private_word1(void *node, void *value);   /* 0x22d468 */
void rw_sky2_alloc_instance_data(void);   /* 0x2345c0 (callback address) */
void rw_sky2_fill_mesh_vertex_packets_dispatch(void);   /* 0x235d58 (callback address) */
void rw_sky2_world_sector_cull_and_setup(void);   /* 0x237a10 (callback address) */
void rw_sky2_node_callback_2(void) AT(0x235cd0);   /* unnamed in the export: material callback slot 2 of the world pipeline (open) */
void RxPipelineNodePS2AllMatGenerateCluster(void *node, Ps2ClusterDef *cluster, int slot);   /* 0x2373d8 */
void rw_ps2all_mat_set_triangle_vu_buffer_sizes(void *node, int a1, int a2, int a3);   /* 0x2376c0 */
void *rw_ps2all_mat_set_pipeline_id(void *node, int id);   /* 0x237910: returns node (verified: its callers use v0) */
void rw_ps2all_mat_set_vu_code_array(void *node, void **code, int count);   /* 0x237938 */
void RxPipelineNodePS2AllMatSetCallBack(void *node, int which, void *callback);   /* 0x2375f8 */
void rw_sky2_split_mesh_begin(void);   /* 0x236550 (callback address) */
void rw_sky2_alloc_pipeline_node_instance(void);   /* 0x236ec0 (callback address) */
void rw_sky2_split_mesh_next_chunk(void);   /* 0x236840 (callback address) */
void rw_sky2_node_callback_7(void) AT(0x236f70);   /* unnamed in the export: the callback in material slot 7 (open) */
RwV3d *RwV3dNormalize(RwV3d *out, RwV3d *in);   /* 0x23f378: returns out (inferred; the caller ignores it) */
void *rw_material_list_get_material(void *list, int index);   /* 0x220168: the list is a geometry's at +0x20 (verified use: hud_scope_models_draw) */
int RwStreamRead(void *stream, void *buffer, int size);   /* 0x23e498: the bytes read (inferred from squad_load) */

/* Batch 44 of the matching run: RenderWare's stream calls as the animation stream callbacks make them (arguments verified from the words; results are tested against 0 only). */
int rw_stream_read_words_swapped(void *stream, void *buffer, int size);   /* 0x23b378 */
int rw_stream_read_data_checked(void *stream, void *buffer, int size);    /* 0x23b458 */
int rw_stream_read_raw_checked(void *stream, void *buffer, int size);     /* 0x23b408 */
int rw_stream_write_words_swapped(void *stream, void *buffer, int size);  /* 0x23b268 */
int rw_stream_write_data(void *stream, void *buffer, int size);           /* 0x23b350 */
int rw_stream_write_raw(void *stream, void *buffer, int size);            /* 0x23b328 */

/* The world section build's RenderWare calls (section_build; arguments verified from the words). */
void *RpWorldStreamRead(void *stream);   /* 0x21b350: reads a world from the stream and returns it (inferred) */
void *rw_world_calculate_bounding_box(void *world, RwBBox *box);   /* 0x223e98: works out the bounding box of a world into box (inferred; the result is not used) */

/* The first four words of RwVideoMode: the original's frame has only these,
 * its window rectangle right after them, though the library fills the whole
 * 0x18 bytes, over the words that follow (verified: the target's sp offsets,
 * which this call's buffer sizes). */
typedef struct VideoModeHead { int width, height, depth, flags; } VideoModeHead;

/* r = a x b, then RenderWare's update of the matrix's flags. */
static __inline__ void compose_and_update(RwMatrix *r, RwMatrix *a, RwMatrix *b)
{
    compose_matrix(r, a, b);
    RwMatrixUpdate(r);
}

#endif
