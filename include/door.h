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
    char unknown_00[0x14];
    int flag_a;                  /* +0x14 word 5: trigger that must be set to open (verified) */
    int flag_b;                  /* +0x18 word 6 (verified) */
    int open_flag;               /* +0x1c word 7: trigger set while open (verified) */
    char unknown_20[0x08];
    int requested;               /* +0x28 word 10: the requested state (verified) */
    float reach;                 /* +0x2c word 11: radius of the someone-near test (verified) */
    int open_sound;              /* +0x30 word 12 (verified) */
    int close_sound;             /* +0x34 word 13 (verified) */
    char unknown_38[0x04];
    int linked_door;             /* +0x3c word 15: declaration index sent message 1 when opening; -1 none (verified) */
    int automatic;               /* +0x40 word 16: opens for anyone but the player (verified) */
    int player_opens;            /* +0x44 word 17: opens for the player (verified) */
    char unknown_48[0x18];
    int solid_body;              /* +0x60 word 24: while open the body's flag bits 0x70000000 are set (verified; role open) */
    char unknown_64[0x0c];
    RwV3d spawn_pos;             /* +0x70 word 28..30: the centre of the someone-near test, actor +0x1d8 (verified) */
    char unknown_7c[0x04];
    int blocked;                 /* +0x80 word 32: door_blocked_check found something in the doorway (verified) */
} DoorData;

#define DOOR_DATA(actor) ((DoorData *)((char *)(actor) + 0x168))
#define BODY_FLAGS(body) (*(unsigned int *)((char *)(body) + 0x154))   /* the body's flag word (open) */

int door_someone_near(Actor *actor);     /* 0x12a398 */
void door_start_open(Actor *actor);      /* 0x12a490 */
int door_blocked_check(Actor *actor);    /* 0x12a598 */
void door_start_close(Actor *actor);     /* 0x12a660 */

void *model_first_atomic(void *clump);   /* 0x1c1e08 */
float *rw_bounding_sphere_world(void *atomic);   /* 0x21c218: centre then radius at +0xc (inferred) */
int body_pair_push_vector(void *body_a, void *body_b, float *out_a, float *out_b);   /* 0x1a3f60 */

#endif
