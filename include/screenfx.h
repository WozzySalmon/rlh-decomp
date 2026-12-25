/* screenfx.h: cinematic mode, the letterbox, screen fades, fog and ring
 * effects (0x1d0768-0x1d1fd8). Addresses from the disassembly (gp =
 * 0x416f70); meanings from the port's frontend-rules.md. */
#ifndef SCREENFX_H
#define SCREENFX_H
#include "rlh.h"
#include "maths.h"
#include "camera.h"

/* Cinematic mode (gp-0x6954, verified): 0 off, 1 on (letterbox rising),
 * 2 ending (letterbox falling; letterbox_update sets 0 at the end). */
extern int cinematic_mode AT(0x41061c);
/* The letterbox's slide, 0 to 0.5, 1/30 per update (verified). */
extern float letterbox_amount AT(0x410620);
/* The screen fade: seconds left (gp-0x6934), the out flag (gp-0x6930:
 * 1 fades to black, 0 from black) and the total (verified: screen_fade). */
extern float fade_time_left AT(0x41063c);
extern int fade_out AT(0x410640);
extern float fade_total AT(0x4112c4);
void fade_draw(void);   /* 0x1d1798: draws the running fade over the frame (its render state calls; inferred) */
/* Input is allowed in a cinematic (script action flag 4; cleared when the
 * mode ends; verified: gaps.md). */
extern int cinematic_input_allowed AT(0x410300);
/* The chase camera's side, 0 when it is not a chase frame (verified:
 * findings.md). */
extern int stick_frame_side AT(0x410138);
/* The struggle manager the HUD reads, 0 when none (verified: ch1-rules.md). */

/* Fog: the packed colour's low three bytes, lowest first, and the range
 * (verified: fog_set_colour, fog_set_range). */
extern unsigned char fog_colour[3] AT(0x410630);
extern float fog_far AT(0x410634);
extern float fog_near AT(0x410638);
void screen_fog_apply(void);   /* 0x1d04b8: sets the fog's render states from the fog globals (inferred from its render state calls) */
void letterbox_draw(float amount, float total);   /* 0x1d05a0: the cinematic letterbox's two black bars, each `amount`/`total` of it (inferred from its two vertices' positions) */

/* Ring effects: four slots of 0x160 bytes, a bit mask of the active ones
 * (the port's animation-rules.md: never enabled in retail). */
typedef struct RingFxParticle {     /* 32 bytes (verified: ring_fx_advance's stride) */
    float x;                     /* +0x00 offset from the slot's origin, cos(angle) * speed * progress (verified) */
    char unknown_04[0x04];       /* +0x04 the offset's y, never written or read: the ring is flat (verified:
                                  * ring_fx_advance, ring_fx_draw_quads) */
    float z;                     /* +0x08 sin(angle) * speed * progress (verified) */
    char pad_0c[0x04];           /* +0x0c the offset vector's unused fourth word (inferred) */
    int angle;                   /* +0x10 table index, masked with 0x7ff (verified) */
    float speed;                 /* +0x14 (verified) */
    float size;                  /* +0x18 half the quad's size (inferred: ring_fx_draw_quads) */
    char pad_1c[0x04];           /* +0x1c rounds the particle to 32 bytes (inferred) */
} RingFxParticle;
typedef struct RingFxView {          /* the slot as ring_fx_advance and ring_fx_draw_quads read it */
    float progress;              /* +0x00 0 to 1, grows 0.02 an update (verified) */
    float fade;                  /* +0x04 (verified use: ring_fx_draw_quads; role inferred) */
    int count;                   /* +0x08 particles in use, up to 10 (verified) */
    char pad_0c[0x04];           /* +0x0c alignment before the origin vector (inferred) */
    float origin[3];             /* +0x10 x, y, z the quads are placed around (verified use) */
    char pad_1c[0x04];           /* +0x1c the origin vector's unused fourth word (inferred) */
    RingFxParticle particles[10];   /* +0x20 */
} RingFxView;
typedef union RingFx { char unknown_00[0x160];         /* the slot's 0x160 bytes: the union's byte view, which gives its size (verified) */RingFxView v; } RingFx;   /* the slot, a union of views under its one name */
extern RingFx ring_fx_slots[4] AT(0x3bbd30);
extern int ring_fx_mask AT(0x410678);
void ring_fx_advance(RingFx *slot);    /* 0x1d1ab8 */
/* The ring effect's four immediate-mode vertices: 0x24 bytes each, the Im3DVertex of renderware.h with its uv named
 * (u at +0x1c and v at +0x20, verified from ring_fx_draw_quads' stores; the rest of +0x10 to +0x1b is open). */
typedef struct RingFxVertex {
    RwV3d position;              /* +0x00 (verified) */
    unsigned char colour[4];     /* +0x0c the byte the effect fades is [0] (verified) */
    RwV3d normal;                /* +0x10 the Im3D vertex's normal, never set (inferred: RenderWare's layout) */
    float u;                     /* +0x1c (verified) */
    float v;                     /* +0x20 (verified) */
} RingFxVertex;
extern RingFxVertex ring_fx_vertices[4] AT(0x49fd20);
void ring_fx_clear(void);                /* 0x1d19b8: clears the mask and the slots */
void ring_fx_draw_quads(RingFx *slot);   /* 0x1d1b70: draws one slot as a small quad per particle (inferred) */
void ring_fx_draw_jump(void);   /* 0x1d1ef8: a two-word jump to the ring effect's draw at 0x1d1a50, no arguments of its own (verified: j) */
void ring_fx_draw(void);   /* 0x1d1a50: draws each active ring effect slot (verified: ring_fx_draw_quads per set bit of the mask, no arguments) */


void ring_fx_update(void);
/* The static view record's vectors (static_view_frame_init 0x1d3460 fills them; addresses and values verified from its stores, roles inferred: the first rows of two 16-byte-row matrices). Each is its own 12-byte global (the original builds each address separately). */
extern RwV3d static_view_up AT_ABS(0x49fdd0);         /* (0, 1, 0) */
extern RwV3d static_view_at AT_ABS(0x49fde0);         /* (0, 0, 1) */
extern RwV3d static_view_position AT_ABS(0x49fdf0);   /* (207, 15, 59) */
extern RwV3d static_view_zero_a AT_ABS(0x49fe30);     /* (0, 0, 0) */
extern RwV3d static_view_zero_b AT_ABS(0x49fe40);     /* (0, 0, 0) */
extern RwV3d static_view_zero_c AT_ABS(0x49fe50);     /* (0, 0, 0) */
extern RwV3d static_view_down AT_ABS(0x49fe60);       /* (0, -1, 0) */
void static_view_frame_init(void);   /* 0x1d3460: sets the vectors above (verified) */
void ring_fx_statics_init(void);   /* 0x1d1f08: the counting loops of a 4 x 10 object array constructor with an empty body (inferred) */

/* The screen static's settings (static_set 0x1ba050 stores them; the port's
 * camera/screen_fx.rs). Fields verified from the stores, roles inferred. */
typedef struct ScreenStatic {
    int id;                      /* +0x00 the first argument */
    float corner_a[2];           /* +0x04 first corner (x, y) */
    float corner_b[2];           /* +0x0c second corner (x, y) */
    int mode;                    /* +0x14 */
    float strength;              /* +0x18 */
} ScreenStatic;
extern ScreenStatic screen_static AT(0x364d60);
void static_reset(void);   /* 0x1ba088: clears the screen static (28 bytes at 0x364d60; inferred) */
void static_draw(void);    /* 0x1ba0a0: static_overlay_draw over the record's corners with rand(), its mode and its strength, while the record's id is set; frame_draw_world calls it every draw (verified) */

/* The motion blur's state (motion_blur_set 0x1ba0f8 stores it; roles inferred, offsets verified). */
typedef struct MotionBlur {
    int active;                  /* +0x00 set to 1 by motion_blur_set */
    float target;                /* +0x04 the first argument (strength to reach; inferred) */
    float from;                  /* +0x08 copy of the +0x0c value at the call (strength to blend from; inferred) */
    float current;               /* +0x0c the current strength (inferred; read only) */
    float duration;              /* +0x10 the second argument (duration; inferred) */
    float duration_copy;          /* +0x14 the second argument again (inferred) */
    struct RwRaster *raster;     /* +0x18 the sub-raster of the camera's the blur draws from (verified: motion_blur_create_raster,
                                    motion_blur_destroy_raster); the record is 28 bytes (both clear 28) */
} MotionBlur;
extern MotionBlur motion_blur AT(0x364d80);

/* One vertex of the blur's full-screen quad, 64 bytes (verified from motion_blur_build_quad's stores; the
 * unknown words are never written there). */
typedef struct MotionBlurVertex {
    float x, y;                  /* +0x00 screen position in pixels */
    float z;                     /* +0x08 RwIm2DGetNearScreenZ() */
    float near_plane;            /* +0x0c the camera's +0x80 (inferred: level.h) */
    float u, v;                  /* +0x10 texture coordinates, offset by half a texel */
    float inverse_near;          /* +0x18 1 / near_plane (inferred) */
    float pad_1c;                /* +0x1c RwIm2DVertex's padding word after recipZ (inferred: RenderWare's PS2 layout) */
    float colour[4];             /* +0x20 red, green, blue, alpha as 0..255 floats (motion_blur_draw_quad stores them from a packed colour) */
    float normal[4];             /* +0x30 RwIm2DVertex's normal and its padding word; nothing writes them (inferred:
                                  * RenderWare's PS2 layout) */
} MotionBlurVertex;
extern MotionBlurVertex motion_blur_quad[4] AT(0x462970);   /* the quad, drawn as an indexed triangle list with motion_blur_quad_indices */
extern short motion_blur_quad_indices[6] AT(0x3647a0);      /* its six indices (inferred from the call: RwIm2DRenderIndexedPrimitive(3, quad, 4, these, 6); contents not read) */
void motion_blur_build_quad(void *view, const int *rect);   /* 0x1ba120: fills the quad for the blur raster; rect is the sub-raster's x, y, width, height (verified) */
typedef struct MotionBlurColour { unsigned char red, green, blue, alpha; } MotionBlurColour;   /* passed by value, spilled and read byte by byte (verified: motion_blur_draw_quad) */
void motion_blur_draw_quad(int raster, MotionBlurColour colour);   /* 0x1ba3e0: colours the quad with colour and draws it twice (verified); raster is what RwRenderStateSet(1, ...) binds */
void motion_blur_update(void);   /* 0x1ba630: fades the blur (30 an update off the duration) and draws it in its grey with the strength as alpha; frame_draw_world calls it every draw (verified) */

#endif
