/* camera.h: the game camera (the one at 0x342060, the port's rlh_state). */
#ifndef CAMERA_H
#define CAMERA_H
#include "maths.h"
#include "actor.h"

typedef struct Camera {
    RwV3d eye;                   /* +0x00 (verified: rlh_trace's camera eye) */
    char pad_0c[0x04];           /* +0x0c the vector's unused fourth word */
    RwV3d target;                /* +0x10 the point looked at (verified: camera_look_at) */
    char pad_1c[0x04];           /* +0x1c the vector's unused fourth word */
    int reset_word_20;           /* +0x20 cleared by camera_reset (verified use; role open) */
    int reset_word_24;           /* +0x24 cleared by camera_reset (verified use; role open) */
    int reset_word_28;           /* +0x28 cleared by camera_reset (verified use; role open) */
    float eye_offset_distance;   /* +0x2c how far camera_update_eye_offset pushes the view translation along the view's third column (verified use; role inferred) */
    float scene_distance;        /* +0x30 the scene camera's distance (its word 12), kept by camera_set_word_30; only
                                  * view_copy reads it (verified) */
    float fov;                   /* +0x34 the view angle in degrees camera_set_view_window was given (verified: stored there; role inferred) */
    int scene_spline;            /* +0x38 the scene camera's spline (its word 11), kept by camera_set_word_38; only
                                  * view_copy reads it (verified) */
    char pad_3c[0x04];           /* +0x3c brings +0x40 to a 16-byte boundary; view_copy skips it (verified) */
    char unknown_40[0x40];       /* +0x40 64 bytes view_copy copies; nothing else reads or writes them (verified: by
                                  * name) */
    float view[4][4];            /* +0x80 the view's rows (verified: rlh_trace's camera rows) */
    int section;                 /* +0xc0 the world section the camera is in, -1 none (verified: camera_place_at returns it) */
    int debug_draw_enabled;      /* +0xc4 the debug overlay's switch, the word system.h declares AT_ABS(0x342124):
                                  * 1 once the view exists (camera_create_view), 0 after a reset
                                  * (verified: both stores, and debug_printf's read) */
    int placed;                  /* +0xc8 camera_place_at sets it to 1 (verified: stored; role open) */
    int near_actors_solid;       /* +0xcc nonzero keeps actors near the camera out of the blended draw pass:
                                  * the script's ChangeCameraTransparentState (action 32) stores (value == 0)
                                  * here and actor_near_camera gives up while it is set (verified: the store
                                  * at 0x34212c = the camera's +0xcc and its one reader) */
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
extern void *game_view AT(0x410244);

/* The game camera (verified: cinematic_mode_set passes its address). */
extern Camera game_camera AT(0x342060);
void camera_create_view(Camera *camera);   /* 0x19ff88: makes the RenderWare camera the game draws with (src/camera_create_view.c) */

void camera_update_eye_offset(Camera *camera);       /* 0x1a0400 */
Camera *camera_reset_menu(Camera *camera);            /* 0x19fb80: returns camera (verified); resets the camera for a menu view and clears debug_draw_enabled (verified: its store) */
void camera_set_view_rows(Camera *camera, RwMatrix *m);   /* 0x1a0208: the view's rows from m, transposed */
int camera_place_at(Camera *camera, float x, float y, float z);   /* 0x1a0358: returns the section */
int camera_place_at_point(Camera *camera, RwV3d *point);   /* 0x1a03a0 */
void camera_look_at(Camera *camera, RwV3d *target);   /* 0x1a0280 */
int camera_section(Camera *camera);                  /* 0x1a0690 */
float camera_fov(Camera *camera);                    /* 0x1a0708 */
RwV3d *camera_position(RwV3d *out, Camera *camera);    /* 0x1a05a8: the eye-offset target word at +0x10 (verified: copies +0x10..0x18) */
extern float game_near_plane AT(0x410248);   /* what camera_set_near last set (verified: stored beside the call) */
extern float game_far_plane AT(0x41024c);    /* camera_set_far likewise */
RwV3d *camera_forward_vector(RwV3d *out, Camera *camera);   /* 0x1a05d0: the view's third column negated */
RwV3d *camera_up_vector(RwV3d *out, Camera *camera);   /* 0x1a0610: the view's up vector (batch 44: arguments from special_fx_update's call) */
void world_section_at(Camera *camera);               /* 0x1a0698 */
void camera_set_section(Camera *camera, int section);   /* 0x1a0680 */
/* 0x19fc68: a shake of amplitude, period, decay and duration (the port's
 * sound-camera-rules.md; argument order verified from creature_queued_shake). */
void camera_shake(Camera *camera, float amplitude, float period, float decay, float duration);
void camera_shake_apply(Camera *camera);   /* 0x19fce0: one update of a running shake: the RenderWare camera's view offset, or 0 and the pad's motor stopped once the shake's duration is past (verified: definition) */

/* A window rectangle in pixels: x, y, width, height (verified: camera_set_view_window). */
typedef struct WindowRect { int x, y, width, height; } WindowRect;
/* 0x19fdf0: sets the view window from two angles in degrees and an aspect ratio, or from `rect` (null: the raster's)
 * (verified: its definition; callers pass 0, the angle twice and the aspect). */
void camera_set_view_window(Camera *camera, WindowRect *rect, float fov_x, float fov_y, float aspect);
Camera *view_copy(Camera *dst, Camera *src);   /* 0x175c90: copies the record, leaving the vectors' fourth words (+0x0c, +0x1c, +0x3c); returns dst */
void camera_store_follow_target(Actor *actor);


void camera_reset(Camera *camera);                    /* 0x1a0490 */
void game_camera_static_init(void);               /* 0x1a0a20: static constructor of game_camera: camera_reset_menu(&game_camera) (verified) */
void camera_update_view_matrix(Camera *camera);       /* 0x1a0098 */
void view_begin_update(void);                         /* 0x1d0348: the render state the view change is made in (inferred) */
void view_end_update(void);                           /* 0x1d0390 */
void view_clear_depth(void);                          /* 0x1cfc98 */
int camera_sphere_visible(Camera *camera, RwV3d *centre, int scale, float radius);   /* 0x1a01b0: 1 when the sphere is in the camera's view; a nonzero `scale` shrinks the radius by 0.82 first (the words: the argument only tests nonzero; the camera used is the global at 0x40fed4, not the argument) */

#endif
