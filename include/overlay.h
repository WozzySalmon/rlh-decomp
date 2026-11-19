/* overlay.h: the overlay pipelines (the static overlay, the shield-flash overlay): their shared state and
 * the VU constants cursor. Addresses and offsets from the disassembly (verified); roles inferred from the port's notes. */
#ifndef OVERLAY_H
#define OVERLAY_H
#include "rlh.h"
#include "maths.h"
#include "renderware.h"
#include "model_instance.h"

/* static_overlay_draw's arguments, kept for its pipeline's callbacks (verified: the stores). */
extern RwV2d static_overlay_a AT(0x410090);   /* 8 bytes copied from the first argument */
extern RwV2d static_overlay_b AT(0x410098);   /* 8 bytes copied from the second */
extern int static_overlay_c AT(0x4100a0);                  /* the third argument */
extern int static_overlay_alpha AT(0x4100a4);              /* the float argument x 128.1, truncated */
extern int static_overlay_d AT(0x4100a8);                  /* the fourth argument */
extern void *static_overlay_pipeline AT(0x4100ac);         /* 0 until it is created; static_overlay_draw does nothing then (verified) */
extern RwMatrix static_overlay_matrix AT(0x41ea60);        /* identity, rebuilt by every static_overlay_draw (verified) */

/* The shield-flash overlay: the record being drawn (set by overlay_atomic_render) and its pipeline. The record is a
 * shield effect (shield_flash_animate hands its ShieldEffect over), so its head is the one shield.h's
 * ShieldEffectParams names: the same words at the same offsets (verified: shield_effect_attach's stores, and
 * overlay_node_render reads all five as floats). */
typedef struct OverlayFlashes {
    float a;                     /* +0x00 the effect's first float (shield.h's ShieldEffectParams.a; role open) */
    float colour[4];             /* +0x04..+0x13 the colour's four bytes as floats, the low byte first (verified: shield_effect_attach's stores) */
    int count;                   /* +0x14 the effect's flash count (shield.h's flash_count_copy); negative: the quad pair of a lone effect is written instead (verified: overlay_write_vu_constants) */
    float words[1];              /* +0x18 the flash values, 20 bytes apart: flash i's are at record offsets 0x18, 0x28 and 0x24 + 20 i (roles open) */
} OverlayFlashes;
extern OverlayFlashes *overlay_source AT(0x4100b8);
extern void *overlay_pipeline AT(0x4100bc);

/* The VU constants stream overlay_write_vu_constants appends to: a cursor of words and a count of quads. */
extern float *vu_constants_cursor AT(0x410d40);
extern int vu_constants_quads AT(0x410d44);
extern float overlay_white[4] AT(0x3e1bd0);   /* 255.0 in x, y, z (verified) */

int static_overlay_draw(RwV2d *a, RwV2d *b, int c, float alpha, int d);   /* 0x1839e8: 1 when there is no pipeline, else 0; the float before d (verified: static_draw's argument moves) */
int overlay_atomic_render(RpAtomic *atomic, OverlayFlashes *source);     /* 0x183c70: returns 0 */
void overlay_write_vu_constants(void);                                   /* 0x183cd0 */
int overlay_node_instance(ModelInstance *instance, RwMatrix **matrix_out);   /* 0x183f40: 0 for a mesh with no parts, else 1 */

/* Batch 39 of the matching run. */
extern Ps2ClusterDef static_cluster_user1 AT(0x41eaa0);   /* a copy of the library's user1 cluster with flags 0x6c00000d, made by static_pipeline_build (verified) */
extern void *static_vu_code_array[32] AT(0x313cd0);        /* the VU code pointers handed to the static overlay's node (verified: 32 entries) */
int static_bridge(void *instance);                        /* 0x182fe8: material callback slot 5 of the static overlay's node (the export's name): returns 1, the instance in a0 */
int static_node_instance(void *instance, float **out_array) AT_FN(0x183618);   /* material callback slot 4: fills a quad per mesh entry; returns 1 (unnamed in the export; written in static_bridge.c) */
void *static_pipeline_build(void);                                    /* 0x183688: the static overlay's render node, 0 when it could not be made (verified shape) */
void *static_pipeline_create_with_default_instance(void *node);       /* 0x183838: the pipeline around the node, 0 on failure (verified) */
int static_pipeline_create(void);                                     /* 0x183928: builds and keeps static_overlay_pipeline; 1 when it exists, else 0 (verified) */
void static_pipeline_destroy(void);                                   /* 0x183970 */
int static_pipeline_init(int a0, int a1, int a2);                     /* 0x1839a0: 1 unless static_pipeline_create returned 1 (verified); its callers pass three zeros, which it ignores */
int static_pipeline_shutdown(void);                                   /* 0x1839c8: returns 0 */
int overlay_pipeline_init(void);                                      /* 0x183c30: returns 0 */
int overlay_pipeline_shutdown(void);                                  /* 0x183c50: returns 0 */
extern void *overlay_vu_code_array[32] AT(0x313d50);   /* the VU code pointers handed to the shield-flash overlay's node (verified: 32 entries) */
int overlay_node_fill_vertices_and_weights(ModelInstance *instance, RwMatrix **matrix_out);   /* 0x184310: material callback slot 4 of the overlay node: fills the mesh's vertex packets and gathers the skin weights unless the geometry has flag 24; returns 1 (verified) */
extern int rp_skin_geometry_offset AT_ABS(0x3c8368);               /* the offset of the skin plugin's data in a geometry (inferred from its use as geometry + offset; unnamed in the export) */
void rw_sky2_fill_mesh_vertex_packets_a(ModelInstance *instance);   /* 0x234db0: the library's vertex-packet fill (other arguments, if any, are not set here) */
void rw_skin_gather_vertex_weights(void *a0, void *skin, void *a2);   /* 0x1f3938: (the instance's word at +0x2c, the geometry's skin data, the callback's second argument's word; roles open) */
int overlay_node_render(struct ModelInstance *instance);             /* 0x184390: material callback slot 5 of the shield-flash overlay's node: writes the object's VU1 packet and returns 1 (verified: the argument in a0, addiu v0,zero,1 before jr ra) */
void *overlay_render_node_create(void);                               /* 0x184e40 */
void *overlay_instance_node_create(void *inner);                      /* 0x184d70: the pipeline around the node (verified) */
int overlay_pipeline_build(void);                                     /* 0x184fd8: builds and keeps overlay_pipeline; 0 when it exists, else 1 (verified) */
void overlay_pipeline_destroy(void);                                  /* 0x185020 */

#endif
