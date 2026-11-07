/* spawner.h: the actor-spawn and spawn-closest entities (src/actor_spawn_*,
 * src/spawn_closest_*): scripted entities whose data starts at actor +0x168.
 * Offsets from the disassembly (verified); roles inferred unless marked. */
#ifndef SPAWNER_H
#define SPAWNER_H
#include "rlh.h"
#include "actor.h"
#include "gameplay.h"
#include "save.h"

int trigger_get(int n);
void scriptent_update_common(Actor *actor);            /* 0x102748 */

/* Data a spawned actor carries: the spawner that made it (actor +0x178) and,
 * for characters, a health-like halfword (actor +0x26c; the alive test the
 * spawners use is >0 or !=0). */
#define SPAWNED_BY(a) (*(Actor **)((char *)(a) + 0x178))
#define SPAWN_HEALTH(a) (*(short *)((char *)(a) + 0x26c))
#define SPAWN_KIND(a) (*(int *)((char *)(a) + 0x28))   /* the type a spawn-closest spawner counts (inferred) */
#define ACTOR_HIDE_FLAGS 0xc        /* hidden (verified: actor.h's flags note: bits 1 and 0xc) */

/* The actor-spawn entity. */
typedef struct ActorSpawnData {
    char unknown_00[0x14];
    int trigger_a;               /* +0x14 must be set (verified) */
    int trigger_b;               /* +0x18 must be set (verified) */
    char unknown_1c[0x04];
    int trigger_c;               /* +0x20 must be clear (verified) */
    char unknown_24[0x18];
    int pending[4];              /* +0x3c declaration indices of the actors it keeps hidden until used; -1 none (verified) */
    int limit;                   /* +0x4c unknown */
    int limit_count;             /* +0x50 spawn count limit; 0 none (inferred) */
    char unknown_54[0x1c];
    int target_decl;             /* +0x70 declaration index of an actor told 0x79 when a spawn is sent 0x12 (inferred) */
    char unknown_74[0x04];
    int initialised;             /* +0x78 the pending actors have been hidden (verified) */
    Actor *last_spawn;           /* +0x7c the player-controlled actor it last spawned; 0 none (inferred) */
    char unknown_80[0x04];
    int spawned;                 /* +0x84 count spawned (verified: serialized) */
    char unknown_88[0x08];
    int busy;                    /* +0x90 nonzero: not idle (inferred) */
} ActorSpawnData;
#define ACTOR_SPAWN_DATA(actor) ((ActorSpawnData *)((char *)(actor) + 0x168))

int spawn_tick(Actor *actor);                          /* 0x103b98 */
int spawn_copy(Actor *actor, void *data);              /* 0x103268 */

/* The spawn-closest entity. */
typedef struct SpawnClosestData {
    char unknown_00[0x14];
    int trigger_a;               /* +0x14 must be set (verified) */
    int trigger_b;               /* +0x18 must be set (verified) */
    char unknown_1c[0x04];
    int trigger_c;               /* +0x20 must be clear (verified) */
    char unknown_24[0x14];
    float period;                /* +0x38 seconds between spawns (inferred) */
    int max_spawns;              /* +0x3c spawns allowed; 0 or less: unlimited (inferred) */
    int pick_random;             /* +0x40 nonzero: spawn_closest_spawn picks a listed actor at random, else one of the two nearest to the player (verified) */
    int mode;                    /* +0x44 sent as the message's data to the listed actors (inferred) */
    Actor **list;                /* +0x48 actors it spawns from (inferred) */
    int list_count;              /* +0x4c (inferred) */
    int spawned;                 /* +0x50 spawns so far (verified: serialized) */
    float timer;                 /* +0x54 seconds to the next spawn (verified) */
    Actor *last;                 /* +0x58 the last actor it spawned; 0 none (inferred) */
    int kind;                    /* +0x5c the type that actor must still have (inferred) */
} SpawnClosestData;
#define SPAWN_CLOSEST_DATA(actor) ((SpawnClosestData *)((char *)(actor) + 0x168))

void spawn_closest_setup(Actor *actor);                /* 0x104828 */
void spawn_closest_spawn(Actor *actor);                /* 0x104228 */
int spawn_closest_may_spawn(Actor *actor);             /* 0x1041d8 */

#endif
