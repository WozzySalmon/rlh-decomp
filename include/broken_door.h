/* broken_door.h: the broken-door actor's data block (actor +0x168; offsets from the disassembly, verified unless marked). */
#ifndef BROKEN_DOOR_H
#define BROKEN_DOOR_H
#include "rlh.h"
#include "actor.h"
#include "rand.h"

typedef struct BrokenDoorData {
    char unknown_00[0x04];       /* +0x00 the model word of the common block head; nothing reads it through this view
                                  * (inferred) */
    int section;                 /* +0x04 the world section the panel is in (written by broken_door_make_panel from world_section_at_fn; verified) */
    char unknown_08[0x0c];       /* +0x08 words 2 to 4 of the common block head; nothing reads them here (verified: no
                                  * use) */
    int door_decl;               /* +0x14 declaration index of the linked door actor (verified use) */
    char unknown_18[0x08];       /* +0x18 words 6 and 7: nothing in the game's code reads them (verified: no use) */
    int max_dents;               /* +0x20 how many dents it makes before it is done (broken_door_update compares the count at +0x48 with it; verified use, role inferred) */
    char unknown_24[0x04];       /* +0x24 word 9: nothing reads it (verified: no use) */
    float delay_min;             /* +0x28 lower limit of the random delay (verified use; role inferred) */
    float delay_max;             /* +0x2c upper limit (verified use; role inferred) */
    char unknown_30[0x04];       /* +0x30 word 12: nothing reads it (verified: no use) */
    float radius;                /* +0x34 how near an actor must come to break the door (broken_door_someone_near's radius; verified use) */
    int trigger;                 /* +0x38 trigger number that breaks the door when set (verified use) */
    int reverse;                 /* +0x3c nonzero: the dent depth is negated (verified use; role inferred) */
    float depth;                 /* +0x40 dent depth, scaled by a random 0.5..1.5 (verified use; role inferred) */
    int state;                   /* +0x44 cleared by init; 1 once the door is broken (verified) */
    int dent_count;              /* +0x48 dents made so far, up to max_dents; init clears it (verified:
                                  * broken_door_update) */
    float delay;                 /* +0x4c the random delay picked by init; broken_door_update counts it down by 1/30 per call (verified; role inferred) */
    int finished;                /* +0x50 set once all the dents are made: the update then does nothing; init clears it
                                  * (verified: broken_door_update) */
} BrokenDoorData;
#define BROKEN_DOOR_DATA(actor) ((BrokenDoorData *)((char *)(actor) + 0x168))

void broken_door_init(Actor *actor);   /* 0x1e6ed0 */
int broken_door_someone_near(float radius, Actor *actor, RwV3d *centre);   /* 0x1e6f30 (args inferred) */
int broken_door_message(Actor *actor, Actor *sender, int message, int arg1, void *arg2);   /* 0x1e83e8: ignores every message, returns 0 (verified; parameters from Actor.message) */
void broken_door_delete(Actor *actor);   /* 0x1e83f0 */
void broken_door_make_panel(Actor *actor, Actor *door);   /* 0x1e6f88 (arguments from broken_door_update's call; roles inferred) */
void broken_door_dent(Actor *actor, float depth);   /* 0x1e7a80 (arguments from broken_door_update's call: a0 the actor, f12 the signed depth; roles inferred) */
void broken_door_update(Actor *actor);   /* 0x1e8260 */

/* The colour the loose panel's mesh is made with (4 bytes: white; verified use: broken_door_make_panel copies it). */
extern unsigned char broken_door_panel_colour[4] AT(0x410938);

#endif
