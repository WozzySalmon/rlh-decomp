/* portal.h: the door portal table (door_register_portal, portals_update, door_portals_clear).
 * A portal joins two world sections; every door that fills the same pair is listed in one entry. Offsets are
 * from the disassembly (verified) unless marked. */
#ifndef PORTAL_H
#define PORTAL_H
#include "rlh.h"
#include "actor.h"
#include "trigger.h"
#include "world.h"
#include "system.h"

#define DOOR_PORTAL_MAX 64              /* 0x1100 / 0x44 (inferred: the clear size is 0x1100) */
#define DOOR_PORTAL_DOORS 10            /* the door list ends at +0x28 (inferred) */

typedef struct DoorPortal {             /* 0x44 bytes (verified: the stride) */
    Actor *doors[DOOR_PORTAL_DOORS];    /* +0x00 the doors that fill this portal (verified) */
    int door_count;                     /* +0x28 (verified) */
    int key;                            /* +0x2c the door's data word 7 at +0x1c: two doors share an entry only when it is equal (verified use; role open) */
    int section_a;                      /* +0x30 the door's data +0x04; -1 none (verified) */
    int section_b;                      /* +0x34 the door's data +0x38 (verified) */
    int trigger;                        /* +0x38 the door's data +0x50: the trigger that swaps the sections (verified) */
    int alt_a;                          /* +0x3c the door's data +0x54: the section shown while the trigger is set (verified use; role inferred) */
    int alt_b;                          /* +0x40 the door's data +0x58 (verified use; role inferred) */
} DoorPortal;

/* The words of a door's data block (actor +0x168) the portal reads that DoorData leaves open. */
typedef struct DoorPortalData {
    char unknown_00[0x04];       /* +0x00 DoorData's model word; the portal does not read it (verified) */
    int section_a;               /* +0x04 (verified) */
    char unknown_08[0x14];       /* +0x08..+0x1b DoorData's words 2 to 6; the portal does not read them (verified) */
    int key;                     /* +0x1c (verified; DoorData calls it open_flag) */
    char unknown_20[0x18];       /* +0x20..+0x37 DoorData's lock_flag to close_sound; the portal does not read them
                                  * (verified) */
    int section_b;               /* +0x38 (verified) */
    char unknown_3c[0x14];       /* +0x3c..+0x4f DoorData's linked_door to keypad_code; the portal does not read them
                                  * (verified) */
    int trigger;                 /* +0x50 (verified) */
    int alt_a;                   /* +0x54 (verified) */
    int alt_b;                   /* +0x58 (verified) */
} DoorPortalData;

extern DoorPortal door_portals[DOOR_PORTAL_MAX] AT(0x3c5fe0);

void door_portals_clear(void);                  /* 0x1e9b68 */
void door_register_portal(Actor *door);         /* 0x1e9b98 */

#endif
