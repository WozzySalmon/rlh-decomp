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

/* The shield-flash overlay: the record being drawn (set by overlay_atomic_render) and its pipeline. */
typedef struct OverlayFlashes {
    char unknown_00[0x14];
    int count;                   /* +0x14 flashes; negative: the quad pair of a lone effect is written instead (verified: overlay_write_vu_constants) */
    float words[1];              /* +0x18 the flash values, 20 bytes apart: flash i's are at record offsets 0x18, 0x28 and 0x24 + 20 i (roles open) */
} OverlayFlashes;
extern OverlayFlashes *overlay_source AT(0x4100b8);
extern void *overlay_pipeline AT(0x4100bc);

/* The VU constants stream overlay_write_vu_constants appends to: a cursor of words and a count of quads. */
extern float *vu_constants_cursor AT(0x410d40);
extern int vu_constants_quads AT(0x410d44);
extern float overlay_white[4] AT(0x3e1bd0);   /* 255.0 in x, y, z (verified) */

int static_overlay_draw(RwV2d *a, RwV2d *b, int c, int d, float alpha);   /* 0x1839e8: 1 when there is no pipeline, else 0 */
int overlay_atomic_render(RpAtomic *atomic, OverlayFlashes *source);     /* 0x183c70: returns 0 */
void overlay_write_vu_constants(void);                                   /* 0x183cd0 */
int overlay_node_instance(ModelInstance *instance, RwMatrix **matrix_out);   /* 0x183f40: 0 for a mesh with no parts, else 1 */

#endif
