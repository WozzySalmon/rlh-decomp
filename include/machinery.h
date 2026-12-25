/* machinery.h: the machinery actors (kinds 0x52 and 0x53 by the data block's
 * word 3). Offsets are from the disassembly (verified) unless marked. */
#ifndef MACHINERY_H
#define MACHINERY_H
#include "rlh.h"
#include "actor.h"
#include "gameplay.h"
#include "player.h"   /* actor_rotate_y */

typedef struct MachineryData {
    int model;                   /* +0x00 (actor +0x168) the model group given to actor_change_model (verified) */
    char unknown_04[0x08];       /* +0x04 words 1 and 2 (world section, draw flags); nothing reads them through this
                                  * view (verified: no use) */
    int type;                    /* +0x0c (actor +0x174) 0x52 or 0x53: which machine (verified; role inferred) */
    char unknown_10[0x04];       /* +0x10 word 4: nothing reads it (verified: no use) */
    int delay;                   /* +0x14 (actor +0x17c) counts down each update; at zero a clip starts (machinery_update; verified) */
    float heading;               /* +0x18 (actor +0x180) heading in degrees; machinery_init turns the actor by it (verified use; unit inferred) */
    int cleared_1c;              /* +0x1c (actor +0x184) cleared by machinery_init (verified; role open) */
    int cleared_20;              /* +0x20 (actor +0x188) cleared by machinery_init (verified; role open) */
} MachineryData;
#define MACHINERY_DATA(actor) ((MachineryData *)((char *)(actor) + 0x168))

void machinery_init(Actor *actor);                                    /* 0x129ae0 */
void machinery_update(Actor *actor);                                 /* 0x129b60 */
void machinery_contact(Actor *actor);                                /* 0x129bb8: does nothing */
int machinery_message(Actor *actor, Actor *sender, int message, int data, void *reply);   /* 0x129bc0 */

#endif
