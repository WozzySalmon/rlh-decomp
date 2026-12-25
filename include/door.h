/* door.h: the Door actors (kind 9): the data block that starts at actor
 * +0x168 (property word N at block offset 4N; the port's prologue-rules.md)
 * and the helpers door_update calls. Offsets are from the disassembly
 * (verified) unless marked. */
#ifndef DOOR_H
#define DOOR_H
#include "rlh.h"
#include "actor.h"
#include "gameplay.h"
#include "trigger.h"
#include "collision.h"   /* body_pair_push_vector */

#define DOOR_KIND_PLAYER 5          /* actor.kind of the player (verified: door_someone_near) */
#define DOOR_MODEL_BLOCKING 0x2d3   /* the model whose closing waits for the doorway to clear (verified: door_start_close) */
#define DOOR_CLIP_OPEN 0x68         /* the open clip, played forward to open and (mode 6) backward to close (verified) */

/* Door states, in the requested state (word 10) and ACTOR_STATE. */
#define DOOR_CLOSED 0
#define DOOR_OPENING 1
#define DOOR_OPEN 2
#define DOOR_CLOSING 4
#define DOOR_LOCKED_OPENING 0x8001
#define DOOR_LOCKED_CLOSING 0x8004

typedef struct DoorData {
    int model;                   /* +0x00 word 0: the model group door_init gives actor_change_model (verified) */
    int world_section_ahead;     /* +0x04 word 1: the world section one unit ahead of the door, -1 unset;
                                  * door_init and iris_door_init find it when either one is unset and the
                                  * portal compares it with the behind one (verified use; role inferred) */
    char unknown_08[0x0c];       /* +0x08 words 2 to 4 (draw flags, type, spawner in the common block head); nothing
                                  * reads them through this view (verified: no use) */
    int flag_a;                  /* +0x14 word 5: trigger that must be set to open (verified) */
    int flag_b;                  /* +0x18 word 6: second trigger that must be set to open (verified) */
    int open_flag;               /* +0x1c word 7: trigger set while the door is open (verified: door_init) */
    int lock_flag;               /* +0x20 word 8: trigger that must be set for the player to open it by hand, message 5 (door_message; verified use, role inferred) */
    float body_mass;             /* +0x24 word 9: the body's mass, answered to message 0x74 (verified: door_message,
                                  * actor_create_body, body_resolve_contact) */
    int requested;               /* +0x28 word 10: the requested state (verified) */
    float reach;                 /* +0x2c word 11: radius of the someone-near test (verified) */
    int open_sound;              /* +0x30 word 12: sound played when it starts to open (verified) */
    int close_sound;             /* +0x34 word 13 (verified) */
    int world_section_behind;    /* +0x38 word 14: the world section one unit behind, -1 unset (as above) */
    int linked_door;             /* +0x3c word 15: declaration index sent message 1 when opening; -1 none (verified) */
    int automatic;               /* +0x40 word 16: opens for anyone but the player (verified) */
    int player_opens;            /* +0x44 word 17: opens for the player (verified) */
    int key_item;                /* +0x48 word 18: an inventory item or weapon type that unlocks a locked door (message 5; verified use, role inferred) */
    int keypad_code;             /* +0x4c word 19: nonzero: a keypad door; passed to keypad_open (verified use, role inferred) */
    int swap_trigger;            /* +0x50 word 20: trigger that swaps the portal's sections (verified:
                                  * door_register_portal) */
    int swap_section_ahead;      /* +0x54 word 21: the section shown for the one ahead while it is set (inferred) */
    int swap_section_behind;     /* +0x58 word 22: the same for the one behind (inferred) */
    char unknown_5c[0x04];       /* +0x5c word 23: nothing reads it */
    int solid_body;              /* +0x60 word 24: while open the body's flag bits 0x70000000 are set (verified; role open) */
    float iris_height;           /* +0x64 word 25: half of it lifts an iris door that snaps to its floor; with
                                  * iris_width it is the blades' aperture ratio (verified use: iris_door_init;
                                  * role inferred) */
    float iris_width;            /* +0x68 word 26: twice the deform record's radius (verified use: iris_door_init;
                                  * role inferred) */
    float iris_open_time;        /* +0x6c word 27: 1/30 over it is the deform record's rate (verified use:
                                  * iris_door_init; role inferred) */
    RwV3d spawn_pos;             /* +0x70 word 28..30: the centre of the someone-near test, actor +0x1d8 (verified) */
    char pad_7c[0x04];           /* +0x7c the vector's unused fourth word */
    int blocked;                 /* +0x80 word 32: door_blocked_check found something in the doorway (verified) */
} DoorData;

/* The invisible door's data block (actor +0x168; invisible_door_update, invisible_door_message): the first words are the door's (DoorData), with the state in word 8. */
typedef struct InvisibleDoorData {
    char unknown_00[0x14];       /* +0x00..+0x13 the block's first five words (model, world section, draw flags, type,
                                  * spawner in the kinds that use them); nothing reads them through this view
                                  * (verified) */
    int flag_a;                  /* +0x14 trigger that must be set (verified) */
    int flag_b;                  /* +0x18 second trigger that must be set (verified) */
    int output;                  /* +0x1c trigger set while open (verified) */
    int state;                   /* +0x20 (verified) */
} InvisibleDoorData;
#define INVISIBLE_DOOR_DATA(actor) ((InvisibleDoorData *)((char *)(actor) + 0x168))
#define DOOR_PANEL_FLAGS(d) (*(unsigned int *)((char *)(d) + 0x28))   /* option bits: 1 starts open?, 2, 4 and 0x10 each leave a wall flag off when set (invisible_door_init; verified use, roles open) */
#define DOOR_PANEL_X(d) (*(float *)((char *)(d) + 0x2c))   /* the panel's size across (invisible_door_init; verified use) */
#define DOOR_PANEL_Z(d) (*(float *)((char *)(d) + 0x30))   /* and its height (verified use) */
void invisible_door_init(Actor *actor);   /* 0x12d9c0 */
void invisible_door_panel(Actor *actor, float x, float z, float y);   /* 0x1a9510: arguments inferred from invisible_door_init's call (the third is 0) */

#define DOOR_DATA(actor) ((DoorData *)((char *)(actor) + 0x168))
#define BODY_FLAGS(body) (*(unsigned int *)((char *)(body) + 0x154))   /* the body's flag word (open) */

int door_someone_near(Actor *actor);     /* 0x12a398 */
void door_start_open(Actor *actor);      /* 0x12a490 */
int door_blocked_check(Actor *actor);    /* 0x12a598 */
void door_start_close(Actor *actor);     /* 0x12a660 */
void door_change_state(Actor *actor, int *data);   /* 0x12aa00: message 0x47 from a sender of kind 0x23 clears flag_a and sets the state 2 (verified) */
int door_message(Actor *actor, Actor *sender, int message, int data, void *reply);   /* 0x12aa28 */
void door_contact(Actor *actor);   /* 0x12ae48: someone touching a closing door asks it to open again (verified) */
void door_init(Actor *actor);      /* 0x12a1a8 */

int portal_door_open(Actor *door);   /* 0x12ae68: 1 when its state (+0x270) is 0, 0x10 or 0x8004: the portal it fills counts as open (verified) */

float *rw_bounding_sphere_world(void *atomic);   /* 0x21c218: centre then radius at +0xc (inferred) */
void invisible_door_delete(Actor *actor);   /* 0x12dcf0 */

#endif
