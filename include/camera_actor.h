/* camera_actor.h: the scene camera, a game actor of kind 11 ("Camera"
 * class) whose property words start at actor +0x168 (the port's
 * docs/research/sound-camera-rules.md, section 3, "Words"). Not the
 * rendering camera (camera.h). Offsets are from the disassembly (verified)
 * unless marked. */
#ifndef CAMERA_ACTOR_H
#define CAMERA_ACTOR_H
#include "attach.h"   /* path_point_position */
#include "rlh.h"
#include "actor.h"
#include "maths.h"

/* The camera's property words, word N at +4N from actor +0x168. Only words
 * some function uses are named. */
typedef struct CameraWords {
    char unknown_00[0x04];       /* word 0: nothing reads it (verified: by name) */
    int forced_section;          /* word 1: the world section to force, -1 none (verified: camera_apply, the port's sound-camera-rules.md) */
    char unknown_08[0x04];       /* word 2: nothing reads it (verified: by name) */
    int class_id;                /* word 3: 0x40-0x4a '@'-'J'; 0x48 'H' (verified) */
    char unknown_10[0x04];       /* word 4: nothing reads it (verified: by name) */
    int flag_a;                  /* word 5: activation trigger A (verified: camera_update's trigger_get) */
    int flag_b;                  /* word 6: activation trigger B, both must be set (verified: camera_update) */
    int flag_out;                /* word 7: output trigger flag (verified) */
    int state;                   /* word 8: 0 idle, 1 active, 2 disabled, 3 forced (verified) */
    float far_distance;          /* word 9: the far clip distance camera_setup applies (verified) */
    float view_window;           /* word 10: passed to camera_set_view_window (verified use; meaning inferred) */
    int spline;                  /* word 11: the camera spline index (verified: camera_setup passes it to the nearest-point search) */
    float distance;              /* word 12: distance parameter, 'C' follow distance (verified) */
    float eye_height;            /* word 13: class 'C' puts the eye this high above the subject's position, before the follow probe (verified use; meaning inferred) */
    float look_height;           /* word 14: class 'C' looks this far above the subject's position (verified use; meaning inferred) */
    unsigned int fog_colour;     /* word 15: packed fog colour; nonzero turns the fog on (verified: camera_setup) */
    float fog_far;               /* word 16: fog far distance (verified use; role inferred) */
    float fog_near;              /* word 17: fog near distance (verified use; role inferred) */
    float activate_range;        /* word 18: an idle camera activates when the declared actor (word 19) is within this flat distance; 0 none (verified use in camera_update; role inferred) */
    int target_decl;             /* word 19: declaration index of the actor it follows; 0 the controlled one (verified use) */
    int lock_decl;               /* word 20: class 'I': the declaration index of the actor it locks on to (verified use in camera_track) */
    float blend;                 /* word 21: blend seconds (verified) */
    int has_start;               /* word 22: nonzero: the camera actor starts at the position in words 46-48 (verified use) */
    int shake_enabled;           /* word 23: passed to camera_set_shake_enabled (verified use) */
    int cinematic;               /* word 24: nonzero: cinematic mode 1 on activation (verified) */
    int look_mode;               /* word 25: classes 'E' / 'F' (and 'G' / 'H'): 2 uses the camera's own rows; 1 and 4 aim at the point beside the subject on the spline's side (4 turned toward the subject by up to 30 degrees); 3 aims along the offset from the tangent; else the look point (verified use in camera_track; meaning inferred) */
    int follow_mode;             /* word 26: 2 or 3 makes the controlled actor the follow target (verified use) */
    int stick_decl;              /* word 27: follow mode 1: the declaration index of the actor whose forward axis gives the stick frame (verified use in camera_update) */
    int stick_spline;            /* word 28: follow modes 2 and 3: the camera spline the stick frame follows (verified use in camera_update) */
    int joint;                   /* word 29: class 'J': the joint of the subject it hangs from (verified use) */
    float joint_offset_y;        /* word 30: class 'J': added to the eye's y (verified use) */
    float joint_offset_x;        /* word 31: class 'J': added to the eye's x (verified use) */
    int hud_flag;                /* word 32 (verified: camera_activate passes it to screen_set_camera_active) */
    int no_recentre;             /* word 33: nonzero stops class 'C' counting the subject standing still and 'E'/'F'
                                  * jumping to the path's end on a press (verified: camera_track) */
    int fog_zone;                /* word 34: nonzero: camera_track blends the fog by the distance from the start position (verified use) */
    float fog_zone_far;          /* word 35: beyond this distance the fog is the end fog (verified use) */
    float fog_zone_near;         /* word 36: within this distance the fog is the camera's own (verified use) */
    float fog_end_far;           /* word 37: the end fog's far distance (verified use) */
    float fog_end_near;          /* word 38: the end fog's near distance (verified use) */
    unsigned int fog_end_colour; /* word 39: the end fog's colour (verified use) */
    float free_look_factor;      /* word 40: clamped 0..1, scales the free look's pitch (verified use; meaning inferred) */
    int walk_segment;            /* word 41: classes 'G' and 'H': the spline segment path_spline_walk is on; saved
                                  * (verified) */
    float blend_time;            /* word 42: seconds into the blend, in 1/30 steps; class 'H' uses it as its walk time
                                  * too; saved (verified: camera_apply, camera_track) */
    float walk_time;             /* word 43: class 'G': the seconds into the spline segment path_spline_walk is at (verified use in camera_track) */
    int eye_section;             /* word 44: the world section of the eye, set again when a blend is finished at once;
                                  * saved (verified: camera_apply) */
    float blend_used;            /* word 45: free look sets it to 0.12 or word 21 (inferred: the blend camera_apply uses) */
    RwV3d start_pos;             /* words 46-48: where the camera actor starts (verified use: camera_setup) */
    float spline_angle;          /* word 49: classes 'E' / 'F': an angle in degrees that turns the offset from the spline (verified use) */
} CameraWords;

typedef struct CameraActor {
    Actor actor;
    char actor_size_check[0x168 - sizeof(Actor)];   /* a compile-time check: zero bytes, negative if Actor grew past +0x168
                                                * (verified) */
    CameraWords words;           /* +0x168 */
} CameraActor;

/* The scene camera in force, 0 none (verified: camera_activate sets it). */
extern CameraActor *scene_camera_current AT(0x40f5dc);
/* Nonzero only after camera_track's class 'D' case; camera_message with
 * message 0 tracks once more with it and clears it (verified; the port's
 * findings.md). It is passed to camera_track, so a camera pointer. */
extern CameraActor *scene_camera_release AT(0x40f5e0);
/* The follow camera's eased obstruction distance (verified: findings.md). */
extern float camera_follow_eased AT(0x40f60c);
/* The free look's state, cleared when it ends (inferred from the port's notes). */
extern int camera_free_look_state AT(0x40f654);
/* The analog-stick mode copied from the pad state (inferred). */
extern int pad_analog_mode AT(0x40f778);
/* Mapped pad buttons (the shoulder pair: bits 0 and 1 together, or bit 2
 * in analog mode; verified from camera_free_look) at 0x34fec0, and the
 * right stick at 0x34ff60 (x) and 0x34ff64 (y) (inferred). */
extern unsigned int pad_buttons AT(0x34fec0);
extern float pad_right_stick[2] AT(0x34ff60);

void camera_setup(CameraActor *camera);              /* 0x110630 */
void camera_update(CameraActor *camera);             /* 0x1151e0 */
void camera_activate(CameraActor *camera);           /* 0x114f80 */
void camera_track(CameraActor *camera);              /* 0x111908 */
void camera_apply(CameraActor *camera, RwV3d *look, RwMatrix *matrix, int lag);   /* 0x1100c8: eases the game camera to the scene camera's place, look point (or view matrix; either may be 0) and field of view; lag nonzero eases the eye 0.2 of the way a call, at most 0.4 (verified) */
void camera_reselect(void);                          /* 0x19ec70 */
int camera_set_focus_actor(Actor *actor);             /* 0x193158: 0 when it already was the focus (verified: its definition); callers holding a CameraActor pass &camera->actor */
int camera_follow_probe(RwV3d *look, RwV3d *eye, RwV3d *out, RwV3d *clear);   /* 0x110ee0: how many probes hit */
Actor *camera_follow_target(void);                  /* 0x193150: the actor the camera follows */
Actor *actor_segment_query(Actor *ignore, RwV3d *p0, RwV3d *p1, RwV3d *out, unsigned int mode, float limit);   /* 0x1944f8: (its float last since 2026-11-21: weapon_area_fire sets it after the pointers, 627 -> 616 aligned words, every other caller as before) the nearest actor the segment p0 -> p1 meets, closer than `limit` (a share of its length), or 0; the hit point goes to `out` (verified: its definition) */
int actor_matrix_look_along(RwMatrix *m, RwV3d *forward, RwV3d *up);  /* 0x18c0a0 */

/* The unit vector of *v on VU0 (lqc2, vmul, vaddy/vaddz, vrsqrt, vmulq),
 * as the camera functions do (verified). */
static __inline__ void camera_vu0_normalize(RwV3d *v)
{
    float t[4] __attribute__((aligned(16)));

    t[0] = v->x; t[1] = v->y; t[2] = v->z; t[3] = 0.0f;
    __asm__ __volatile__(
        "lqc2 $vf5, %0\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vrsqrt Q, $vf0w, $vf4x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf5, $vf5, Q\n\t"
        "vnop\n\t"
        "sqc2 $vf5, %0\n\t"
        : "+m"(t));
    v->x = t[0]; v->y = t[1]; v->z = t[2];
}

float actor_distance_xz(Actor *a, Actor *b);   /* flat distance between two actors (the name is the export's) */
void actor_point_ahead(RwV3d *out, Actor *actor, float distance);   /* 0x192d00: writes to *out the point `distance` ahead of the actor along its forward vector, from its position (a0 is the output pointer, as a hidden struct return would be; nothing is returned: v0 is left unset; verified) */
void camera_jitter(float scale, int range);   /* shakes the RenderWare view offset by a random x and y (the port's notes; args by register) */
/* camera_update's swap: a camera queued to take over (verified use; roles inferred). */
extern CameraActor *camera_queued_current AT(0x40f610);   /* the scene_camera_current to restore when the swap happens */
extern CameraActor *camera_queued_release AT(0x40f614);   /* likewise scene_camera_release */
extern int camera_swap_pending AT(0x40f618);              /* nonzero: waiting for camera_swap_target to be updated */
extern CameraActor *camera_swap_target AT(0x40f61c);      /* the camera whose update performs the swap */
extern int camera_jitter_frames AT(0x40f5ec);             /* camera_update jitters the view and counts this down */
void cinematic_mode_set(int mode);   /* 0x1d0838 */
int cinematic_mode_get(void);   /* 0x1d0960 */

#endif
