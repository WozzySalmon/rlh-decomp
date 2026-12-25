/* girder.h: the Girder entity (type 106 AT_GIRDER): a flag starts it
 * toppling about two joints to the floor in n updates. Up to 4 falls at once,
 * each with a slot (the port's findings.md; offsets verified from the
 * disassembly, roles inferred). */
#ifndef GIRDER_H
#define GIRDER_H
#include "rlh.h"
#include "actor.h"
#include "maths.h"
#include "attach.h"
#include "actor_update.h"

/* The girder's data block (actor +0x168). */
typedef struct GirderData {
    char unknown_00[0x14];       /* +0x00..+0x13 the common block head; nothing reads it through this view (verified:
                                  * no use) */
    int trigger;                 /* +0x14 the trigger that starts the fall (verified: girder_update) */
    int state;                   /* +0x18 0 waiting, 1 falling, 2 landed (verified) */
} GirderData;
#define GIRDER_DATA(actor) ((GirderData *)((char *)(actor) + 0x168))
#define GIRDER_SLOT(actor) ACTOR_FIELD(actor, int, 0x184)   /* the fall slot it was given (verified) */

/* One fall in progress, 0xc0 bytes. */
typedef struct GirderFall {
    RwV3d joint2; float joint2_w;     /* +0x00 joint 2's world position, refreshed each step (verified) */
    RwV3d joint3; float joint3_w;     /* +0x10 joint 3's (verified) */
    RwV3d pivot; float pivot_w;       /* +0x20 the pivot the girder turns about: (0, 0, 2.5) (verified) */
    float floor_height;               /* +0x30 the floor under the girder, 10 down; its own height when none (verified) */
    char pad_34[0x0c];                /* +0x34 alignment before the vector at +0x40 (inferred) */
    RwV3d zero_scaled; float zero_scaled_w;   /* +0x40 minus the start matrix's x axis scaled by 0.0 (verified; role open, a zero) */
    char unknown_50[0x04];            /* +0x50 before the two turn rates; nothing writes or reads it (inferred: the
                                       * unused x of a vector of turn rates) */
    float turn_y;                     /* +0x54 80 / steps: turned about y each step in degrees (inferred; port: slot +0x54) */
    float turn_z;                     /* +0x58 degrees about z each step (inferred) */
    char pad_5c[0x04];                /* +0x5c alignment before start_position (inferred) */
    RwV3d start_position; float start_w;      /* +0x60 where the girder started (verified) */
    RwMatrix start_matrix;                    /* +0x70 its matrix then (verified) */
    int steps;                        /* +0xb0 updates left; the fall is done below 0 (verified) */
    char pad_b4[0x0c];                /* +0xb4 rounds the slot to 0xc0 bytes (inferred) */
} GirderFall;

extern GirderFall girder_falls[4] AT(0x4519e0);
extern int girder_next_slot AT(0x410440);        /* the slot the next fall takes, 0 to 3 (verified) */
extern int girder_falling AT(0x410448);          /* cleared by girder_update after each fall step (verified; role open) */

void girder_start_fall(Actor *actor);            /* 0x1b31d8 */
int girder_fall_step(Actor *actor);              /* 0x1b34f0: nonzero once the fall is done */
void girder_update(Actor *actor);                /* 0x1b35f8 */
void girder_statics_init(void);                  /* 0x1b3680: only the counting loop of an emptied constructor over 4 objects (inferred) */

void actor_rotate_z_about_pivot(Actor *actor, int angle, RwV3d *pivot);   /* 0x194250 */
void actor_rotate_y_about_pivot(Actor *actor, int angle, RwV3d *pivot);   /* 0x1942d0 */
/* actor_joint_world_position (actor_update.h), path_point_position (attach.h;
 * it returns the attachment's matrix, typed as a vector there: girder_start_fall
 * copies 0x40 bytes from it; verified) and actor_target_position (attach.h). */

#endif
