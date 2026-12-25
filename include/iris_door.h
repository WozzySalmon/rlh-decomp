/* iris_door.h: the iris doors (an actor of the door kind with a deform
 * record). The actor's data block is the door's (DoorData in door.h; word 10
 * is the state: 0 closed, 1 opening, 2 open, 4 closing, 0x10 locked-by-key,
 * 0x8000 locked) but word 30 (actor +0x1e0) is the index of its deform
 * record. Offsets verified from the disassembly unless marked. */
#ifndef IRIS_DOOR_H
#define IRIS_DOOR_H
#include "rlh.h"
#include "door.h"

#define IRIS_RING_POINTS 30   /* points in each of the mesh's rings (verified: the deform loop) */
typedef struct IrisBlade {
    float x;                     /* +0x00 open (not read by iris_door_deform) */
    float y;                     /* +0x04 (verified use) */
    float z;                     /* +0x08 (verified use) */
    float w;                     /* +0x0c open */
} IrisBlade;

/* One iris door's deform record: 0x210 bytes each in a table at 0x451de0. */
typedef struct IrisDoorDeform {
    float radius;                /* +0x00 the aperture radius (word 26 / 2 per the port's notes; verified use in iris_door_deform) */
    float ellipse_ratio;         /* +0x04 word 25 / word 26, the aperture's height over its width: the blades' y is the sine times it, the mesh's half height the radius times it (verified use: iris_door_init, iris_door_blade_dirs, iris_door_build_mesh; meaning from the port's world-rules) */
    float opening;               /* +0x08 how open it is, 0 closed to 1 open */
    float rate;                  /* +0x0c the change per update */
    float opening_drawn;         /* +0x10 the opening copied after the last deform (inferred) */
    char pad_14[0x0c];           /* +0x14 alignment before the blades at +0x20 (inferred) */
    IrisBlade blades[IRIS_RING_POINTS];   /* +0x20 the unit directions of the ring's points in the door plane (y, z used); iris_door_deform scales them per ring (verified use) */
    int in_use;                  /* +0x200 1 while a door has this record: iris_door_init takes the first 0 one and sets it, iris_door_release clears it (verified use) */
    int contact_off;             /* +0x204 nonzero: iris_door_contact does nothing (verified use; role open) */
    char pad_208[8];             /* +0x208 rounds the record to 0x210 bytes (inferred) */
} IrisDoorDeform;
extern IrisDoorDeform iris_door_deforms[] AT(0x451de0);

#define IRIS_DOOR_INDEX(actor) (*(int *)((char *)(actor) + 0x1e0))   /* word 30 of the data block: the index into iris_door_deforms */
#define IRIS_DOOR_DEFORM(actor) (&iris_door_deforms[IRIS_DOOR_INDEX(actor)])

int iris_door_someone_near(Actor *actor);    /* 0x1b5920 */
void iris_door_update(Actor *actor);         /* 0x1b5a18 */
int iris_door_serialize(Actor *actor, int mode, char *buffer);   /* 0x1b6160 */
int iris_door_message(Actor *actor, Actor *sender, int message, int data, void *reply);   /* 0x1b6220 */
void iris_door_contact(Actor *door, Actor *other);   /* 0x1b5c28: an actor touching the door: if it crossed the door's plane since its last position, moves it back along the bounce (the port's notes: inferred) */
void iris_door_deform(IrisDoorDeform *deform, void *clump);   /* 0x1b5538: reshapes the door's clump for its opening (args inferred from iris_door_update) */
void iris_door_init(Actor *actor);           /* 0x1b5170 (arguments inferred) */
void iris_door_release(Actor *actor);        /* 0x1b60a8: removes and destroys the door's clump, geometry and first material, and frees its deform slot (inferred) */
void iris_door_blade_dirs(IrisDoorDeform *deform);   /* 0x1b4a38: fills the record's 30 unit directions around a circle (the port's notes: inferred) */
void iris_door_build_mesh(Actor *actor, IrisDoorDeform *deform, int alpha);   /* 0x1b4b50: builds the door's disc mesh (5 rings of 30 vertices) and makes its clump; the third argument is 128 or 255 (iris_door_init passes 128 when data word 28 is set, else 255; roles inferred) */

#endif
