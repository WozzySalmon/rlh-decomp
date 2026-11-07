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

/* RenderWare's bounding box: the largest corner first (verified:
 * model_is_helper_atomic builds one with RwBBoxInitialize / RwBBoxAddPoint;
 * the order is RenderWare's own, sup then inf). */
typedef struct RwBBox {
    RwV3d sup;                   /* +0x00 */
    RwV3d inf;                   /* +0x0c */
} RwBBox;

/* RenderWare functions the model code calls (names from the export). */
RwMatrix *RwFrameGetLTM(void *frame);                                      /* 0x243668: the frame's world matrix */
RwMatrix *RwMatrixUpdate(RwMatrix *m);                                     /* 0x23d1a8: clears bits 16 and 17 of the flags word at m+0xc and returns m (verified: disassembly) */
void *RwFrameTransform(void *frame, RwMatrix *m, int combine);             /* 0x2431f0: returns the frame (verified: disassembly) */
void *RpGeometryLock(void *geometry, int mode);                            /* 0x21ef40: the geometry, 0 on failure (verified: sway_apply_to_mesh, automap_paint test it) */
void *RpGeometryUnlock(void *geometry);                                    /* 0x21dec0: result unused by the game (open) */
void *RwV3dTransformPoints(RwV3d *out, RwV3d *in, int count, void *matrix);   /* 0x23f470 */
RwBBox *RwBBoxInitialize(RwBBox *box, RwV3d *point);                       /* 0x23fa90 */
RwBBox *RwBBoxAddPoint(RwBBox *box, RwV3d *point);                         /* 0x23fac8 */
void RpClumpForAllAtomics(void *clump, void *callback, void *data);        /* 0x21d230: every caller ignores the result (RenderWare returns the clump) */
void *RpClumpClone(void *clump);                                           /* 0x21c490 */
void *RpClumpDestroy(void *clump);                                         /* 0x21d398 */
void *RpWorldAddClump(void *world, void *clump);                           /* 0x225628 */
void *RpWorldRemoveClump(void *world, void *clump);                        /* 0x2256f8 */
void *RpSkinGeometryGetSkin(void *geometry);                               /* 0x1f2d88 */
void *rw_skin_atomic_set_pipeline_wrapper(void *atomic, int a1);          /* 0x1f2e18 */
void *rw_frame_hanim_hierarchy(void *frame);                               /* 0x2168b0: the frame's HAnim hierarchy, 0 none (inferred) */
void *RpGeometryGetUserDataArray(void *frame, int index);               /* 0x1f6aa8: really the frame's user data (verified by use) */
void RpHAnimHierarchyUpdateMatrices(void *hierarchy);            /* 0x215e00 */
int RpUserDataArrayGetNumElements(void *array);                         /* 0x1f6b20 */
void RtQuatConvertFromMatrix(float *quat, void *matrix);                                           /* 0x26e4d0 */
void RtQuatRotate(float *quat, float *axis, float angle, int combine);   /* 0x26e0b8 */
int RwBBoxContainsPoint(void *box, RwV3d *point) AT(0x23fb68);
void RwCameraSetFarClipPlane(void *camera, float distance) AT(0x2420d0);
void RwCameraSetNearClipPlane(void *camera, float distance) AT(0x241ff8);
int RwEngineGetCurrentVideoMode(void);
void RwFrameForAllObjects(void *frame, void *callback, void *data);     /* 0x2430e8 */
void RwMatrixInvert(RwMatrix *inverse, RwMatrix *matrix) AT(0x23c788);
void RwMatrixMultiply(RwMatrix *dst, void *a, void *b);      /* 0x23d018: args inferred */
void RwV3dTransformVectors(RwV3d *out, RwV3d *in, int count, RwMatrix *matrix) AT(0x23f4a0);

#endif
