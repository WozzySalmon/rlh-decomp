/* camera_blend.h: what camera_apply 0x1100c8 keeps between updates while it blends the game camera. */
#ifndef CAMERA_BLEND_H
#define CAMERA_BLEND_H
#include "rlh.h"
#include "maths.h"

/* The game camera's eye, look point and view rows as the blend began
 * (verified: camera_apply saves them when the blend timer is 0; the pad
 * words between are never written). */
typedef struct CameraBlendStart {
    RwV3d eye;                   /* +0x00 */
    unsigned int pad_0c;
    RwV3d look;                  /* +0x10 camera_position's result; its sum of components being 0 means no look point was set (verified) */
    unsigned int pad_1c;
    RwMatrix rotation;           /* +0x20 camera_rotation's rows (verified; the first three are blended) */
} CameraBlendStart;
extern CameraBlendStart camera_blend_start AT(0x411850);

/* Nonzero: the next camera_apply ends the blend at once (the timer takes
 * the length) and puts the game camera in the section of word 44, then
 * clears this (verified; who sets it open). */
extern int camera_blend_finish AT(0x40f5e8);
/* Set to 1 by camera_apply when a blend runs; never read there (verified; role open). */
extern int camera_blend_flag_a AT(0x40f5f0);
extern int camera_blend_flag_b AT(0x40f5f4);

#endif
