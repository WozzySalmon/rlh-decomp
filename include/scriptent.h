/* scriptent.h: script entities that sit at actor +0x168 and are driven by
 * trigger flags: the "use" entity (scriptent_use_message,
 * scriptent_update_common), one-frame triggers, the actor mover, the movie
 * player, and the spawner (spawn_*) with its slots. Offsets are from the
 * disassembly (verified) unless marked; roles are inferred from the code. */
#ifndef SCRIPTENT_H
#define SCRIPTENT_H
#include "rlh.h"
#include "path.h"
#include "trigger.h"
#include "actor_create.h"   /* actor_create */

/* Actor fields outside the Actor record's named part. */
#define ACTOR_SERIAL(a)  OFS(a, int, 0x28)         /* +0x28 changes when the record is reused; a spawner remembers it per slot (inferred: spawn_copy_dead) */
#define ACTOR_DATA(a)    ((char *)(a) + 0x168)     /* the type-specific data block */

/* The "use" entity's data block (actor +0x168): fires when its trigger
 * flags allow and the player uses it or comes within range. */
typedef struct ScriptEntData {
    char unknown_00[0x14];
    int flag_a;                  /* +0x14 trigger that must be set (verified) */
    int flag_b;                  /* +0x18 second trigger that must be set (verified) */
    int output_set;              /* +0x1c trigger set when it fires (verified) */
    int flag_blocked;            /* +0x20 trigger that must be clear (verified) */
    int output_clear;            /* +0x24 trigger cleared when it fires (verified) */
    float range;                 /* +0x28 reach; 0 none (verified) */
    int needs_use;               /* +0x2c nonzero: only a use message (0x2c) fires it; zero: scriptent_update_common fires it (verified) */
    int user_type;               /* +0x30 actor type that may use it (verified) */
    unsigned int cone;           /* +0x34 view-cone angle passed to actor_in_view_cone (inferred) */
} ScriptEntData;

/* The one-frame trigger's data block (actor +0x168): the same first fields as
 * ScriptEntData, then the watched actor and a mode. */
typedef struct OneFrameTriggerData {
    char unknown_00[0x14];
    int flag_a;                  /* +0x14 must be set; cleared on firing (verified) */
    int flag_b;                  /* +0x18 must be set; cleared on firing (verified) */
    int output;                  /* +0x1c set for one update (verified) */
    int flag_blocked;            /* +0x20 must be clear; cleared on firing (verified) */
    int watched_decl;            /* +0x24 declaration index of the watched actor (verified) */
    int mode;                    /* +0x28 0 none, 0xb: watched actor's health, 0x1d/0x1e: the global flag (verified) */
} OneFrameTriggerData;

#define SCRIPTENT(a) ((ScriptEntData *)ACTOR_DATA(a))
#define SCRIPTENT_READY 1        /* actor +0x270 state: armed (verified) */

/* scriptent_use_message 0x102460 is declared in gameplay.h: (actor, sender (a1), message, data, data2 (open)). */
void scriptent_update_common(Actor *actor);   /* 0x102748 */
void movie_player_fire(Actor *actor);                /* 0x102280 */
void actor_move_fire(Actor *actor);                  /* 0x102008 */

/* Spawner: data block at actor +0x168 (offsets from there); four slots. */
typedef struct SpawnSlot {
    Actor *actor;                /* the creature spawned into it; 0 empty (verified) */
    int serial;                  /* its ACTOR_SERIAL when spawned; a different one later means the record was reused (verified: spawn_copy_dead) */
} SpawnSlot;

typedef struct SpawnerData {
    char unknown_00[0x38];
    int clip_pending;            /* +0x38 nonzero: the next spawn plays clip 0x68 on the spawner once (verified) */
    int template_decl[4];        /* +0x3c declaration index of the actor copied into each slot; -1 none (verified) */
    float delay;                 /* +0x4c respawn delay in seconds; 0: no delay mode (verified) */
    int max_total;               /* +0x50 stop after this many spawns; 0 or less unlimited (verified) */
    int messages[4];             /* +0x54 value sent (message 0x2b) to the copy of slot i; -1 none (verified) */
    int mode;                    /* +0x64 spawn_tick mode 0..4 (verified) */
    int at_template;             /* +0x68 nonzero: spawn at the template's position, else at the spawner's (verified) */
    int keep_corpses;            /* +0x6c zero: a slot also counts as gone when its creature's health is 0 or less (inferred) */
    int allowed_decl;            /* +0x70 declaration index of the actor asked (message 0x77) whether spawning is allowed (verified) */
    char unknown_74[0x0c];
    float countdown;             /* +0x80 seconds to the next respawn; falls by 1/30 per tick (verified) */
    int total;                   /* +0x84 spawns so far (verified) */
    SpawnSlot *slots;            /* +0x88 the four slots (verified) */
    char unknown_8c[0x04];
    int counter;                 /* +0x90 second spawn counter (open) */
} SpawnerData;

#define SPAWNER(a) ((SpawnerData *)ACTOR_DATA(a))

int spawn_copy_dead(SpawnSlot *slot, int health_counts);   /* 0x103218 */
Actor *spawn_copy(Actor *spawner, int slot);               /* 0x103268 */
int spawn_allowed(Actor *spawner);                         /* 0x1034a0 */
Actor *spawn_mode3(Actor *spawner);                        /* 0x1034f0 */
Actor *spawn_mode1(Actor *spawner);                        /* 0x1036f8 */
Actor *spawn_mode2(Actor *spawner);                        /* 0x1038d0 */
Actor *spawn_mode0(Actor *spawner);                        /* 0x103ad8 */
Actor *spawn_tick(Actor *spawner);                         /* 0x103b98 */
int scriptent_make_room_under_cap(void);                   /* 0x1030a8 */
void body_sync_to_actor(Actor *actor);                     /* 0x1a9468 */

typedef struct ActorListNode { char unknown_00[0x34]; struct ActorListNode *next; } ActorListNode;
extern ActorListNode *actor_spawn_list AT(0x33da64);       /* a linked list (+0x34) spawn_copy counts into spawn_list_length (open) */
extern int spawn_list_length AT(0x40f540);                 /* scratch: its length (inferred) */
extern int creature_cap __attribute__((section(".data")));   /* 0x40f548, the export names it */
extern int one_frame_flag AT(0x40f538);                    /* set by a one-frame trigger of mode 0x1e, cleared by 0x1d (open) */

#endif
