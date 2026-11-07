/* camera.h: the game camera (the one at 0x342060, the port's rlh_state). */
#ifndef CAMERA_H
#define CAMERA_H
#include "maths.h"

typedef struct Camera {
    RwV3d eye;                   /* +0x00 (verified: rlh_trace's camera eye) */
    char unknown_0c[0x04];
    RwV3d target;                /* +0x10 the point looked at (verified: camera_look_at) */
    char unknown_1c[0x18];
    float fov;                   /* +0x34 the view angle in degrees camera_set_view_window was given (verified: stored there; role inferred) */
    char unknown_38[0x48];
    float view[4][4];            /* +0x80 the view's rows (verified: rlh_trace's camera rows) */
    char unknown_c0[0x10];
    float shake_amplitude;       /* +0xd0 camera_shake's amplitude (verified: stored; role inferred) */
    float shake_period;          /* +0xd4 (verified: stored) */
    float shake_decay;           /* +0xd8 (verified: stored) */
    float shake_duration;        /* +0xdc (verified: stored) */
    float shake_step;            /* +0xe0 set to 1/30 (verified) */
    int shake_enabled;           /* +0xe4 camera_shake does nothing when 0 (verified) */
} Camera;

/* The RenderWare camera the game draws with (verified: camera_set_view_window
 * calls RwCameraSetViewWindow on it; +0x60 is its raster, whose +0xc and
 * +0x10 are the width and height). */
extern void *game_view __attribute__((section(".data")));

/* The game camera (verified: cinematic_mode_set passes its address). */
extern Camera game_camera AT(0x342060);

void camera_update_eye_offset(Camera *camera);
/* 0x19fc68: a shake of amplitude, period, decay and duration (the port's
 * sound-camera-rules.md; argument order verified from creature_queued_shake). */
void camera_shake(Camera *camera, float amplitude, float period, float decay, float duration);

#endif
