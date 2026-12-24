/* camera_track.h: what camera_track 0x111908 keeps between updates, and the
 * routines it calls that no other header declares. Roles are inferred from
 * how camera_track reads and writes them (addresses verified). */
#ifndef CAMERA_TRACK_H
#define CAMERA_TRACK_H
#include "camera_scene.h"

/* Set once the cut's focus reset (camera_focus_reset) has run this update;
 * cleared at the head of every camera_track (verified). */
extern int camera_focus_reset_done AT(0x40f5d8);
/* What the scene camera in force and the releasing one were when a scope or
 * guided view released the cameras (verified writes; role inferred). */
extern CameraActor *camera_saved_current AT(0x40f610);
extern CameraActor *camera_saved_release AT(0x40f614);
/* Nonzero once a scope view saved them; the camera that did (inferred). */
extern int camera_saved_valid AT(0x40f618);
extern CameraActor *camera_saved_by AT(0x40f61c);
/* The class the last camera_track ran: 'C' follow, 'I' lock-on (verified). */
extern int camera_last_class AT(0x40f620);
/* The camera that last ran camera_track (verified). */
extern CameraActor *camera_last_tracked AT(0x40f624);
/* Classes 'E' / 'F': which side (1 or -1) of the spline the camera sat on last update (inferred). */
extern int camera_spline_side AT(0x40f628);
/* Class 'C': seconds the subject has stood still, up to 3 (inferred). */
extern float camera_idle_time AT(0x40f62c);
/* Class 'C': nonzero while the camera swings round behind the subject (inferred). */
extern int camera_swing AT(0x40f630);
/* Class 'C': the shoulder button (or stick) that was down last update (inferred). */
extern int camera_turn_held AT(0x40f634);
/* Class 'C': the follow distance at the last cut (inferred). */
extern float camera_cut_distance AT(0x40f638);
/* Class 'C': an angle in radians that vec_rotate_y_table turns a scratch vector by; never written by camera_track (open). */
extern float camera_turn_angle AT(0x40f63c);
/* Classes 'F' / 'E': nonzero once the first update has run (inferred). */
extern int camera_spline_f_started AT(0x40f640);
extern int camera_spline_e_started AT(0x40f644);   /* 0x40f640 is 'F' (0x1128cc), 0x40f644 is 'E' (0x113164) */
/* Class 'I': counts 0 to 9 the updates the line to the target has been blocked (inferred). */
extern int camera_lockon_blocked AT(0x40f648);
/* Class 'I': updates to go before the blend restarts (inferred). */
extern int camera_lockon_countdown AT(0x40f64c);
/* Raised by a cut (verified: camera_track 'C' consumes it, shifting the eye; role inferred). */
extern int camera_cut_pending AT(0x40f658);
/* Class 'I': update_counter at the head of the last update (inferred). */
extern int camera_lockon_stamp AT(0x40f65c);
/* Class 'C': update_counter at the last follow update (verified use). */
extern unsigned int camera_follow_stamp AT(0x41116c);
/* Class 'I': the target last locked on (inferred). */
extern Actor *camera_lockon_target AT(0x411170);
/* Class 'I': nonzero while a lock-on is held (inferred). */
extern int camera_lockon_held AT(0x411174);
/* Class 'I': update_counter at its last update (inferred). */
extern unsigned int camera_lockon_update AT(0x411178);
/* Nonzero: class 'I' leaves the lock-on direction as it is (verified use; role open). */
extern int camera_lockon_frozen AT(0x40f800);
/* The points class 'F' (0x4118b0) and 'E' (0x4118c0) keep for the spline search (inferred). */
extern RwV3d camera_spline_f_point AT(0x4118b0);
extern RwV3d camera_spline_e_point AT(0x4118c0);

void camera_free_look(CameraActor *camera, Actor *subject);          /* 0x110b60 */
float camera_follow_distance(CameraActor *camera, RwV3d *look, RwV3d *eye, RwV3d *trail);   /* 0x111570 */
float vec3_distance_squared(RwV3d *a, RwV3d *b);                     /* 0x1b96a8: dx*dx + dy*dy + dz*dz */
int actor_sight_line(Actor *a, Actor *b);                            /* 0x196a98: nonzero when a can see b (inferred from camera_track's use) */
/* The index (as a float) of the camera spline's point nearest *pos, searched from `start` within `radius`; writes the point to *out (inferred from camera_track's use). */
float path_spline_nearest(RwV3d *out, RwV3d *pos, int spline, RwV3d *last, float radius, float start);   /* 0x193868 */
float camera_path_end_toward(RwV3d *out, RwV3d *forward, int spline, float start);   /* 0x110a60 (inferred from camera_track's use) */
struct Player;
void player_empty_hook(struct Player *p);                /* does nothing; camera_track passes it the controlled actor, player_message the player (verified) */
int path_spline_walk(RwV3d *out, int spline, int *index, float *time);   /* 0x193c78 */

#endif
