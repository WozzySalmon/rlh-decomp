/* camera_actor.h: the scene camera, a game actor of kind 11 ("Camera"
 * class) whose property words start at actor +0x168 (the port's
 * docs/research/sound-camera-rules.md, section 3, "Words"). Not the
 * rendering camera (camera.h). Offsets are from the disassembly (verified)
 * unless marked. */
#ifndef CAMERA_ACTOR_H
#define CAMERA_ACTOR_H
#include "rlh.h"
#include "actor.h"
#include "maths.h"

/* The camera's property words, word N at +4N from actor +0x168. Only words
 * some function uses are named. */
typedef struct CameraWords {
    char unknown_00[0x0c];       /* words 0-2 */
    int class_id;                /* word 3: 0x40-0x4a '@'-'J'; 0x48 'H' (verified) */
    char unknown_10[0x04];
    int flag_a;                  /* word 5: activation trigger flag (verified) */
    int flag_b;                  /* word 6: activation trigger flag (verified) */
    int flag_out;                /* word 7: output trigger flag (verified) */
    int state;                   /* word 8: 0 idle, 1 active, 2 disabled, 3 forced (verified) */
    float far_distance;          /* word 9: the far clip distance camera_setup applies (verified) */
    float view_window;           /* word 10: passed to camera_set_view_window (verified use; meaning inferred) */
    int spline;                  /* word 11: the camera spline index (verified: camera_setup passes it to the nearest-point search) */
    float distance;              /* word 12: distance parameter, 'C' follow distance (verified) */
    char unknown_34[0x08];       /* words 13-14 */
    unsigned int fog_colour;     /* word 15: packed fog colour; nonzero turns the fog on (verified: camera_setup) */
    float fog_far;               /* word 16: fog far distance (verified use; role inferred) */
    float fog_near;              /* word 17: fog near distance (verified use; role inferred) */
    char unknown_48[0x04];       /* word 18 */
    int target_decl;             /* word 19: declaration index of the actor it follows; 0 the controlled one (verified use) */
    char unknown_50[0x04];       /* word 20 */
    float blend;                 /* word 21: blend seconds (verified) */
    int has_start;               /* word 22: nonzero: the camera actor starts at the position in words 46-48 (verified use) */
    int shake_enabled;           /* word 23: passed to camera_set_shake_enabled (verified use) */
    int cinematic;               /* word 24: nonzero: cinematic mode 1 on activation (verified) */
    char unknown_64[0x04];       /* word 25 */
    int follow_mode;             /* word 26: 2 or 3 makes the controlled actor the follow target (verified use) */
    char unknown_6c[0x14];       /* words 27-31 */
    int hud_flag;                /* word 32 (verified: camera_activate passes it to screen_set_camera_active) */
    char unknown_84[0x1c];       /* words 33-39 */
    float free_look_factor;      /* word 40: clamped 0..1, scales the free look's pitch (verified use; meaning inferred) */
    int word41;                  /* word 41: saved (camera_serialize); meaning open */
    float word42;                /* word 42: saved; camera_free_look clears it (meaning open) */
    char unknown_ac[0x04];       /* word 43 */
    int word44;                  /* word 44: saved; meaning open */
    float blend_used;            /* word 45: free look sets it to 0.12 or word 21 (inferred: the blend camera_apply uses) */
    RwV3d start_pos;             /* words 46-48: where the camera actor starts (verified use: camera_setup) */
} CameraWords;

typedef struct CameraActor {
    Actor actor;
    char unknown_pad[0x168 - sizeof(Actor)];   /* a negative size here means Actor grew past +0x168 */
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
void camera_activate(CameraActor *camera);           /* 0x114f80 */
void camera_track(CameraActor *camera);              /* 0x111908 */
void camera_apply(CameraActor *camera, RwV3d *look, int a2, int a3);   /* 0x1100c8; a2, a3 open */
void camera_reselect(void);                          /* 0x19ec70 */
int camera_set_focus_actor(CameraActor *camera);     /* 0x193158: 0 when it has none (verified use) */
void screen_set_camera_active(int flag);             /* 0x172ed8 */
void cinematic_mode_set(int mode);                   /* 0x1d0838 */
int cinematic_mode_get(void);                        /* 0x1d0960 */
void trigger_set(int n, int value);                  /* 0x193000 */
int serialize_u32(void *field, char *buffer, int mode);      /* 0x1cc170 */
int save_word(void *field, char *buffer, int mode);          /* 0x1cc1b0: like serialize_u32 for a float */
int camera_follow_probe(RwV3d *look, RwV3d *eye, RwV3d *out, RwV3d *clear);   /* 0x110ee0: how many probes hit */
void camera_follow_target(void);                     /* 0x193150 */
void *actor_segment_query(int a0, RwV3d *from, RwV3d *to, RwV3d *out, int options, float radius);   /* 0x1944f8: the actor hit or 0 */
int collision_line_test(RwV3d *from, RwV3d *to, RwV3d *out, float *fraction);   /* 0x1a37d0 */
int actor_matrix_look_along(RwMatrix *m, RwV3d *forward, RwV3d *up);  /* 0x18c0a0 */
void vec3_mul_matrix(RwV3d *out, RwMatrix *m, RwV3d *v);               /* 0x1b7458 */
RwV3d *path_point_position(void *attach);           /* 0x192970 */
RwV3d *actor_target_position(void *target);         /* 0x1929b8 */
void matrix_identity(RwMatrix *m);                  /* 0x1b7888 */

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

#endif
