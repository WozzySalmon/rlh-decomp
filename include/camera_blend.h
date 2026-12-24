/* camera_blend.h: what camera_apply 0x1100c8 keeps between updates while it blends the game camera. */
#ifndef CAMERA_BLEND_H
#define CAMERA_BLEND_H
#include "rlh.h"
#include "maths.h"

/* A vector and a matrix as the original keeps them: 16-byte vectors with the last word unused, and a matrix copied
 * by 64-bit words (inferred: the frame's slots, the copies). */
typedef struct { RwV3d v; float unused; } __attribute__((aligned(16))) PaddedVec;
typedef struct { RwMatrix m; } __attribute__((aligned(16))) AlignedMatrix;

/* The game camera's eye, look point and view rows as the blend began (verified: camera_apply saves them when the
 * blend timer is 0, and builds the three addresses apart). */
extern PaddedVec camera_blend_eye AT_ABS(0x411850);
extern PaddedVec camera_blend_look AT_ABS(0x411860);          /* camera_position's result; a sum of 0 means no look point was set (verified) */
extern AlignedMatrix camera_blend_rotation AT_ABS(0x411870);  /* camera_rotation's rows; the first three are blended (verified) */

/* Nonzero: the next camera_apply ends the blend at once (the timer takes
 * the length) and puts the game camera in the section of word 44, then
 * clears this (verified; who sets it open). */
extern int camera_blend_finish AT(0x40f5e8);
/* Set to 1 by camera_apply when a blend runs; never read there (verified; role open). */
extern int camera_blend_flag_a AT(0x40f5f0);
extern int camera_blend_flag_b AT(0x40f5f4);

#endif
