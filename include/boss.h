/* boss.h: the boss fights' shared records and globals (boss57, boss5e ...).
 * Offsets are from the disassembly (verified) unless marked. */
#ifndef BOSS_H
#define BOSS_H
#include "rlh.h"
#include "actor.h"
#include "path.h"

/* A boss ambush point: an actor of kind 0x38 (kind_lists[0x38]) whose own
 * record, past the Actor, holds a type (4 for the boss's ambush point), a
 * path-node index and the node it resolves to (boss_find_ambush). */
typedef struct BossAmbushPoint {
    Actor actor;
    char unknown_168[0x14];
    int type;                    /* +0x17c 4: the boss ambush point (verified) */
    char unknown_180[0x0c];
    int node_index;              /* +0x18c path node index; -1 none (verified) */
    char unknown_190[0x04];
    PathNode *node;              /* +0x194 the node, resolved by boss_find_ambush (verified) */
} BossAmbushPoint;

#define KIND_BOSS_AMBUSH 0x38    /* the actor kind of a BossAmbushPoint (inferred from kind_lists[0x38]) */

extern int boss_ambush_group AT(0x40f564);     /* the ambush node's group; -1 none (boss_find_ambush; verified) */
extern Actor *boss_ambush_actor AT(0x40f568);  /* the ambush point found; 0 none (verified) */
extern int boss57_last_stage AT(0x40f560);     /* the stage boss57_update last ran (verified use) */
extern Actor *boss57_weapon AT(0x411158);      /* the weapon boss57_arm made; 0 before (verified) */
extern int boss57_state_flag AT(0x41115c);     /* cleared by boss57_update when it finds no ambush point and by creature message 0x47 sub-code 0x11 (verified; role open) */
extern RwV3d boss57_clip148_offset AT(0x411830);   /* model scale x creature_clip_travel_offset for clip 148 (verified; role inferred: the leap's travel) */
extern RwV3d boss57_clip146_offset AT(0x411840);   /* the same for clip 146 (verified) */

#endif
