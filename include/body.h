/* body.h: an actor's collision body and the wall list (the port's
 * docs/research/findings.md, collision rows). */
#ifndef BODY_H
#define BODY_H
#include "actor.h"

/* The wall segments gathered around a body: 200 of 16 bytes, the count
 * at +0xc80 (the port's function notes, inferred). */
typedef struct WallSegment { float ax, az, bx, bz; } WallSegment;
typedef struct WallList {
    WallSegment seg[200];
    int count;                   /* +0xc80 */
} WallList;

extern WallList body_walls AT(0x4365a0);
extern int body_walls_ready AT(0x410288);   /* set once body_walls is initialised */

typedef struct Body {
    char unknown_00[0x04];
    Actor *actor;                /* +0x04 */
    char unknown_08[0x14];
    int sweep_flag;              /* +0x1c passed on to collision_sweep_world (meaning open) */
    char unknown_20[0x14];
    float step;                  /* +0x34 height step (inferred) */
    char unknown_38[0x48];
    float travel_start;          /* +0x80 the travel before this update (inferred) */
    char unknown_84[0x0c];
    RwV3d offset;                /* +0x90 the sweep start, from its frame's position */
    char unknown_9c[0x14];
    RwMatrix *frame;             /* +0xb0 */
    char unknown_b4[0x0c];
    RwV3d pos;                   /* +0xc0 where the update ends (verified) */
    char unknown_cc[0x14];
    RwV3d start;                 /* +0xe0 where the update started (verified) */
    char unknown_ec[0x04];
    RwV3d from_actor;            /* +0xf0 the body's offset from the actor's position (inferred: actor_move_body) */
    char unknown_fc[0x18];
    float travel;                /* +0x114 distance moved across the floor, summed (inferred) */
    char unknown_118[0x08];
    RwV3d slide;                 /* +0x120 slide direction (verified) */
    char unknown_12c[0x04];
    int slide_count;             /* +0x130 updates the slide is kept (10; verified) */
} Body;

#endif
