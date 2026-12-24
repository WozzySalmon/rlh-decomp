/* chase.h: the stick frame and the chase run (scripted chases along a
 * spline camera: ch1-rules.md in the port's docs/research). Addresses from
 * the disassembly (gp = 0x416f70); labels verified unless marked. */
#ifndef CHASE_H
#define CHASE_H
#include "rlh.h"
#include "actor.h"
#include "maths.h"

/* A stick frame: the direction the stick's "forward" means in the world
 * (flattened by the chase run), 16 bytes. */
typedef struct StickFrame {
    RwV3d direction;
    float unknown_0c;            /* +0x0c open: no src file reads or writes it (inferred: padding that makes a frame 16 bytes, as stick_frame_next at 0x33d4c0 shows) */
} StickFrame;
/* Two frames of their own, not an array (verified: actor_turn builds each address apart, 2026-12-23). */
extern StickFrame stick_frame AT(0x33d4b0);        /* the one actor_chase_stick_frame returns and the chase run reads */
extern StickFrame stick_frame_next AT(0x33d4c0);   /* used while a refocus is under way without a hold (inferred) */

extern int camera_refocus AT(0x410154);            /* raised by camera_focus_reset, cleared by player_chase_run (role inferred) */
extern int camera_hold_pending AT(0x410158);       /* camera_focus_reset's argument: nonzero keeps frame 0 (role inferred) */
extern float stick_copy[2] AT(0x410140);           /* the pad's stick x and y read as floats by camera_focus_reset (verified; role inferred) */

extern int pad_stick_x AT(0x34fee0);               /* the mapped stick's x, a signed integer; /128 for the chase run's steer (verified) */
extern int pad_stick_y AT(0x34fee4);               /* the next word, copied beside it by camera_focus_reset (verified; role inferred) */
#define PAD_CHASE_RIGHT 0x8000                     /* raw pad bits player_chase_run reads from pad_buttons when the stick is centred (verified) */
#define PAD_CHASE_LEFT  0x2000

int actor_face_direction(RwMatrix *out, RwV3d *direction, RwV3d *up);   /* 0x18c268: fills out's first three rows (verified use) */
StickFrame *actor_chase_stick_frame(void);         /* 0x194c50 */
void camera_set_stick_frame(RwV3d *direction);     /* 0x194c60 */
int player_chase_run(Actor *actor, int buttons);   /* 0x194d10; the second argument is not read (verified: player_aim_and_fire passes it) */

#endif
