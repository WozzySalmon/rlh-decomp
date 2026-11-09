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

/* Ring effects: four slots of 0x160 bytes, a bit mask of the active ones
 * (the port's animation-rules.md: never enabled in retail). */
typedef struct RingFxParticle {     /* 32 bytes (verified: ring_fx_advance's stride) */
    float x;                     /* +0x00 offset from the slot's origin, cos(angle) * speed * progress (verified) */
    char unknown_04[0x04];
    float z;                     /* +0x08 sin(angle) * speed * progress (verified) */
    char unknown_0c[0x04];
    int angle;                   /* +0x10 table index, masked with 0x7ff (verified) */
    float speed;                 /* +0x14 (verified) */
    float size;                  /* +0x18 half the quad's size (inferred: ring_fx_draw_quads) */
    char unknown_1c[0x04];
} RingFxParticle;
typedef struct RingFxView {          /* the slot as ring_fx_advance and ring_fx_draw_quads read it */
    float progress;              /* +0x00 0 to 1, grows 0.02 an update (verified) */
    float fade;                  /* +0x04 (verified use: ring_fx_draw_quads; role inferred) */
    int count;                   /* +0x08 particles in use, up to 10 (verified) */
    char unknown_0c[0x04];
    float origin[3];             /* +0x10 x, y, z the quads are placed around (verified use) */
    char unknown_1c[0x04];
    RingFxParticle particles[10];   /* +0x20 */
} RingFxView;
typedef union RingFx { char unknown_00[0x160]; RingFxView v; } RingFx;   /* the slot, a union of views under its one name */
extern RingFx ring_fx_slots[4] AT(0x3bbd30);
extern int ring_fx_mask AT(0x410678);
void ring_fx_advance(RingFx *slot);    /* 0x1d1ab8 */
/* The ring effect's four immediate-mode vertices: 0x24 bytes each, the Im3DVertex of renderware.h with its uv named
 * (u at +0x1c and v at +0x20, verified from ring_fx_draw_quads' stores; the rest of +0x10 to +0x1b is open). */
typedef struct RingFxVertex {
    RwV3d position;              /* +0x00 (verified) */
    unsigned char colour[4];     /* +0x0c the byte the effect fades is [0] (verified) */
    char unknown_10[0x0c];
    float u;                     /* +0x1c (verified) */
    float v;                     /* +0x20 (verified) */
} RingFxVertex;
extern RingFxVertex ring_fx_vertices[4] AT(0x49fd20);
void ring_fx_clear(void);                /* 0x1d19b8: clears the mask and the slots */
void ring_fx_draw_quads(RingFx *slot);   /* 0x1d1b70: draws one slot as a small quad per particle (inferred) */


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

/* The motion blur's state (motion_blur_set 0x1ba0f8 stores it; roles inferred, offsets verified). */
typedef struct MotionBlur {
    int active;                  /* +0x00 set to 1 by motion_blur_set */
    float target;                /* +0x04 the first argument (strength to reach; inferred) */
    float from;                  /* +0x08 copy of the +0x0c value at the call (strength to blend from; inferred) */
    float current;               /* +0x0c the current strength (inferred; read only) */
    float duration;              /* +0x10 the second argument (duration; inferred) */
    float duration_copy;          /* +0x14 the second argument again (inferred) */
} MotionBlur;
extern MotionBlur motion_blur AT(0x364d80);

#endif
