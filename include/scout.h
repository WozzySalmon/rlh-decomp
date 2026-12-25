/* scout.h: the scout-pod spawner (an entity whose data starts at actor
 * +0x168) and the pods it grows on a host creature and releases. Offsets
 * from the disassembly (verified) unless marked; roles inferred. */
#ifndef SCOUT_H
#define SCOUT_H
#include "rlh.h"
#include "actor.h"
#include "creature.h"

typedef struct ScoutSpawnerData {
    char unknown_00[0x14];       /* +0x00 declaration words 0 to 4; no scout function reads them (verified: no use
                                  * found) */
    int host_decl;               /* +0x14 declaration index of the creature the pods grow on (verified use) */
    int max_live;                /* +0x18 no pod is released while pods_live is at or above this (verified use) */
    int release_total;           /* +0x1c pods to release before it stops (verified use) */
    int pod_decl;                /* +0x20 declared actor scout_pod_create makes the pods from (verified use) */
    char unknown_24[0x0c];       /* +0x24 declaration words 9 to 11; no scout function reads them (verified: no use
                                  * found) */
    float release_delay;         /* +0x30 seconds between releases (verified use; role inferred) */
    float grow_time;             /* +0x34 seconds a pod takes to grow, and the age a pod must reach to be released (verified use) */
    int land_node[4];            /* +0x38 the path node each pod slot lands on, copied into the pod when released (verified use) */
    int trigger;                 /* +0x48 must be set for it to act (verified) */
    Creature *pod[4];            /* +0x4c the pod of each slot; 0 none (verified) */
    float pod_age[4];            /* +0x5c seconds each pod has grown (verified) */
    int pods_live;               /* +0x6c pods released and alive; scout_pod_destroy takes one off (verified) */
    Actor *host;                 /* +0x70 the creature the pods grow on (verified) */
    float release_timer;         /* +0x74 counts down to the next release (verified) */
    int running;                 /* +0x78 set by message 1, cleared by 2 or when all are released (verified) */
    int released;                /* +0x7c pods released so far (verified) */
} ScoutSpawnerData;
#define SCOUT_SPAWNER_DATA(actor) ((ScoutSpawnerData *)((char *)(actor) + 0x168))

/* scout_pod_create 0x12b808: the pod of a slot (0 to 3), made from a declared actor on the host (args inferred from scout_spawner_update). */
Creature *scout_pod_create(Actor *host, int decl, int slot);
void scout_pod_offset(int slot, RwV3d *offset, RwV3d *rotation);   /* 0x12b6b8 */
void scout_pod_grow(Actor *spawner, Creature *pod, float *age, float host_scale);   /* 0x12bc58 */
void scout_pod_place(Creature *pod, Actor *host);   /* 0x12bcf0 */
/* A routine merged into scout_pod_grow's export (0x12bcc0, no jr of its
 * own before it): the destroy hook scout_pod_place gives a pod. It takes
 * one off the owner's pods_live when the owner has kind 3, then deletes
 * the creature (written in scout_pod_grow.c). */
void scout_pod_destroy(Actor *pod) AT_FN(0x12bcc0);
void scout_spawner_update(Actor *actor);   /* 0x12c098 */
void scout_spawner_init(Actor *actor);   /* 0x12b670 */
int scout_spawner_message(Actor *actor, Actor *sender, int message, void *data, void *reply);   /* 0x12c3e0 */

#endif
