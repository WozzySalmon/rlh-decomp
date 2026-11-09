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
extern void *struggle_manager AT(0x40f810);

/* Fog: the packed colour's low three bytes, lowest first, and the range
 * (verified: fog_set_colour, fog_set_range). */
extern unsigned char fog_colour[3] AT(0x410630);
extern float fog_far AT(0x410634);
extern float fog_near AT(0x410638);

/* Ring effects: four slots of 0x160 bytes, a bit mask of the active ones
 * (the port's animation-rules.md: never enabled in retail). */
typedef struct RingFx { char unknown_00[0x160]; } RingFx;
extern RingFx ring_fx_slots[4] AT(0x3bbd30);
extern int ring_fx_mask AT(0x410678);
void ring_fx_advance(RingFx *slot);    /* 0x1d1ab8 */

void ring_fx_update(void);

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
