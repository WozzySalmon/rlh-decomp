/* camera_scene.h: what camera_setup 0x110630 touches beside the camera actor's words. */
#ifndef CAMERA_SCENE_H
#define CAMERA_SCENE_H
#include "camera_actor.h"
#include "camera.h"
#include "screenfx.h"

/* Nonzero: scene cameras do not track or set up (verified: head of camera_setup / camera_track; the port's sound-camera-rules.md). */
extern int camera_scene_suspended AT(0x4103b8);
/* The fog is on (set by camera_setup from the camera's fog colour word; inferred). */
extern int fog_enabled AT(0x410618);
/* The squared distance class 'F' stores; camera_setup zeroes it (verified: match-checks.md). */
extern float camera_lag_distance AT(0x40f5e4);
/* The index (as a float) of the camera spline's nearest point, set by camera_setup for classes 'E' / 'F' (verified: findings.md). */
extern float camera_spline_start AT(0x40f650);

void camera_set_far(Camera *camera, float distance);          /* 0x1a0520 */
float camera_far(Camera *camera);                               /* 0x1a0530: the far plane camera_set_far stored (verified from the words; the camera is never read) */
void camera_set_near(Camera *camera, float distance);         /* 0x1a0510 */
void camera_set_word_30(Camera *camera, float value);         /* 0x1a0700 */
void camera_set_word_38(Camera *camera, int value);           /* 0x1a0710 */
void camera_set_follow_target(Actor *actor);                  /* 0x1931e8 */
void fog_set_colour(unsigned int packed);                     /* 0x1d1950 */
void fog_set_range(float near_distance, float far_distance);  /* 0x1d1970 */
/* 0x1936b0: it never reads its fourth parameter (verified: no $f12 use in its
 * code), and camera_setup passes word 12, the camera's distance, there: the
 * original's declaration had one more float than this header (verified:
 * camera_setup matches every word only with it). */
float path_spline_nearest_point_index(RwV3d *pos, int spline, RwV3d *out, float limit);

float vec3_distance_squared_xz(RwV3d *a, RwV3d *b);                      /* 0x1b9680: the squared distance over x and z (verified) */
void camera_look_point(Actor *viewer, Actor *target, int joint, RwV3d *out);   /* 0x1108b0 */
void camera_set_shake_enabled(Camera *camera, int flag);   /* 0x1a0718 */

#endif
