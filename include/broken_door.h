/* broken_door.h: the broken-door actor's data block (actor +0x168; offsets from the disassembly, verified unless marked). */
#ifndef BROKEN_DOOR_H
#define BROKEN_DOOR_H
#include "rlh.h"
#include "actor.h"
#include "rand.h"

typedef struct BrokenDoorData {
    char unknown_00[0x14];
    int door_decl;               /* +0x14 declaration index of the linked door actor (verified use) */
    char unknown_18[0x10];
    float delay_min;             /* +0x28 lower limit of the random delay (verified use; role inferred) */
    float delay_max;             /* +0x2c upper limit (verified use; role inferred) */
    char unknown_30[0x14];
    int state;                   /* +0x44 cleared by init (verified; role open) */
    int field_48;                /* +0x48 cleared by init (verified; role open) */
    float delay;                 /* +0x4c the random delay picked by init (verified; role inferred) */
    int field_50;                /* +0x50 cleared by init (verified; role open) */
} BrokenDoorData;
#define BROKEN_DOOR_DATA(actor) ((BrokenDoorData *)((char *)(actor) + 0x168))

void broken_door_init(Actor *actor);   /* 0x1e6ed0 */
int broken_door_someone_near(float radius, Actor *actor, RwV3d *centre);   /* 0x1e6f30 (args inferred) */

#endif
