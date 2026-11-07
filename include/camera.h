/* camera.h: the game camera (the one at 0x342060, the port's rlh_state). */
#ifndef CAMERA_H
#define CAMERA_H
#include "maths.h"

typedef struct Camera {
    RwV3d eye;                   /* +0x00 (verified: rlh_trace's camera eye) */
    char unknown_0c[0x04];
    RwV3d target;                /* +0x10 the point looked at (verified: camera_look_at) */
    char unknown_1c[0x64];
    float view[4][4];            /* +0x80 the view's rows (verified: rlh_trace's camera rows) */
} Camera;

/* The game camera (verified: cinematic_mode_set passes its address). */
extern Camera game_camera AT(0x342060);

void camera_update_eye_offset(Camera *camera);
/* 0x19fc68: a shake of amplitude, period, decay and duration (the port's
 * sound-camera-rules.md; argument order verified from creature_queued_shake). */
void camera_shake(Camera *camera, float amplitude, float period, float decay, float duration);

#endif
