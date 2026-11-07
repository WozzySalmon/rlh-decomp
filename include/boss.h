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

extern int boss57_gun_started AT(0x40f58c);    /* set to 1 by the first update of boss57_gun_phase; never read back (verified; role open) */
extern float boss57_gun_timer AT(0x40f588);    /* seconds the gun phase waits before firing again; set by boss57_gun_phase (verified) */
extern RwV3d boss57_gun_goal AT(0x411800);     /* the point the boss runs to in the gun phase (verified) */

extern int boss57_melee_started AT(0x40f584);   /* set to 1 by the first update of boss57_melee_phase; never read back (verified; role open) */
extern int boss57_melee_attacks AT(0x40f574);   /* run attacks made since the last charge: cleared on a leap's landing, counted in phase 3 (verified) */
extern int boss57_melee_volleys AT(0x40f578);   /* shots fired in the current volley of phases 11 and 12; three end it (verified) */
extern float boss57_melee_leap_ratio AT(0x40f57c);   /* |clip 148 offset y| x (goal height - player height) / clip 148 offset z: the speed of the leap's approach (verified; role inferred) */
extern float boss57_melee_timer AT(0x40f580);   /* seconds phase 11 waits before the next shot (verified) */
extern RwV3d boss57_melee_goal AT(0x4117f0);    /* the far point the boss leaps to in phases 8 to 9 (verified) */

extern int boss5e_started AT(0x411160);          /* set by boss5e_update's first update, which also records the two below (verified) */
extern Actor *boss5e_owner AT(0x411164);         /* the boss's Actor.owner at its first update: told message 114 and 1 (verified; role inferred) */
extern RwV3d boss5e_start_pos AT(0x411810);      /* the boss's position at its first update: phase 2 runs back to it (verified) */
extern int boss5e_last_state AT(0x411128);       /* the state boss5e_update saw last in phase 1 (verified) */
extern int boss5e_countdown AT(0x40f5a8);        /* attacks phase 1 waits for before phase 2: set to 1 in phase 0, counted down when state 0x8000001 ends (verified) */

extern int boss5c_hits AT(0x411148);             /* attacks (state 0x8000001 endings) seen in phase 6; three end the phase (verified) */
extern float boss5c_glow_timer AT(0x41114c);     /* seconds phase 8 keeps away from the player (verified) */
extern float boss5c_pause_timer AT(0x411150);    /* seconds phase 5 waits (verified) */
extern int boss5c_last_state AT(0x411154);       /* the state boss5c_update saw last in phase 6 (verified) */
extern float boss5c_timer AT(0x411168);          /* seconds left in phases 2 and 3 (verified) */

#endif
