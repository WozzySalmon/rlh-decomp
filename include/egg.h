/* egg.h: the egg sacks and hatchlings (the alien egg sequence): sack
 * actors that drop above the player and burst into hatchlings. Offsets
 * from the disassembly (verified) unless marked; roles from the port's
 * function-notes (inferred). */
#ifndef EGG_H
#define EGG_H
#include "rlh.h"
#include "actor.h"
#include "gameplay.h"

/* An egg sack actor: an Actor, then its data block from +0x168. */
typedef struct EggSack {
    Actor actor;
    char unknown_168[0x14];      /* +0x168 declaration words 0 to 4; no egg function reads them (verified: no use
                                  * found) */
    int burst_effect;            /* +0x17c an effect id egg_sack_burst starts instead of its explosion when nonzero (verified use) */
    float burst_radius;          /* +0x180 the blast's radius, and the reach of its damage (verified use) */
    int burst_damage;            /* +0x184 the damage a burst does (hit type 4) to each actor within reach (verified use) */
    float scale;                 /* +0x188 egg_sack_init copies it to Actor.model_scale (verified; role inferred) */
    float gravity;               /* +0x18c multiplies 9.8 / 30 per update in egg_sack_fall; egg_sacks_drop divides by it (verified use) */
    char unknown_190[0x08];      /* +0x190 declaration words 10 and 11; no function reads them (verified: no use found) */
    int hatch_count;             /* +0x198 hatchlings a burst makes at most (verified use) */
    int hatch_decl;              /* +0x19c declaration index of the creature the hatchlings are made from; negative none (verified use) */
    int hatch_limit;             /* +0x1a0 egg_hatchling_count the burst keeps below (verified use) */
    char unknown_1a4[0x08];      /* +0x1a4 declaration words 15 and 16; no function reads them (verified: no use found) */
    int sound;                   /* +0x1ac the sound egg_sacks_drop starts (actor_play_sound's result; verified store, role inferred) */
    char unknown_1b0[0x04];      /* +0x1b0 declaration word 18; no function reads it (verified: no use found) */
    float fall_speed;            /* +0x1b4 vertical speed, cleared when the drop starts and reduced by gravity each update (verified) */
    RwV3d start;                 /* +0x1b8 where the drop started (egg_sack_drop_one; verified store, use open) */
    float fall_time;             /* +0x1c4 seconds left to fall: set by egg_sacks_drop, 0.18 added by drop_one, 1/30 off each update (verified) */
    char unknown_1c8[0xa8];      /* +0x1c8 nothing in the egg code touches it before state at +0x270 (verified: no use
                                  * found) */
    int state;                   /* +0x270 same word as ACTOR_STATE: 1 landed, 2 waits for its clip, 5 falling, 6 bursting (egg_sack_update; verified) */
} EggSack;

/* The table of registered sacks: egg_sack_init appends one (verified). */
typedef struct EggSackSlot {
    Actor *sack;                 /* +0x00 */
    int dropped;                 /* +0x04 set by egg_sacks_drop when the sack is dropped (verified); egg_sacks_done tests it (inferred role) */
} EggSackSlot;

extern EggSackSlot egg_sack_table[32] AT(0x4127c0);
extern int egg_sack_count AT(0x4111ac);              /* registered sacks (egg_sack_init; verified) */
extern int egg_sacks_pending AT(0x4111b0);           /* sacks not yet dropped: incremented by egg_sack_init (verified), message 1 drops them */
extern float egg_ground_y AT(0x4111b4);              /* the height the first sack was registered at (egg_sack_init; verified) */
extern float egg_player_y AT(0x4111b8);              /* the player's height when the sacks were dropped (egg_sacks_drop; verified) */
extern int egg_hatchling_count AT(0x4111bc);         /* live hatchlings (egg_hatchling_delete; verified use) */
extern void (*egg_hatchling_callback)(Actor *) AT(0x4111c0);   /* run when a hatchling is removed (verified; argument open) */
extern int egg_unknown_4111c4 AT(0x4111c4);       /* cleared by egg_state_clear; use open */
extern float egg_drop_timer AT(0x4111c8);            /* ticked down by 1/30 each update of the first sack (verified; role open) */

/* The egg spawners (egg_spawner_*; the actors that throw eggs): 32 registered at most. Their counters are the
 * originals' own gp-relative words (declared OWN in the files that use them): 0x40f6d0 egg_spawner_count,
 * 0x40f6d4 egg_launch_count, 0x40f6d8 egg_manager_state. */
typedef struct EggSpawnerSlot {
    Actor *spawner;              /* +0x00 a registered spawner (egg_spawner_init; verified) */
    int used;                    /* +0x04 nonzero once egg_spawner_manager picked it for a launch (verified) */
} EggSpawnerSlot;
extern Actor *egg_launch_table[32] AT(0x412640);       /* the egg of each launch slot; 0 free (egg_spawner_launch stores, egg_spawner_manager refills; verified) */
extern EggSpawnerSlot egg_spawner_table[32] AT(0x4126c0);   /* the registered spawners (egg_spawner_init; verified) */
#define EGG_MANAGER_IDLE 0         /* egg_manager_state values (egg_spawner_message, egg_spawner_manager; verified) */
#define EGG_MANAGER_RUNNING 1
#define EGG_MANAGER_DONE 2

extern RwRGBA egg_burst_colour_a AT_ABS(0x40f6e0);   /* the colours of a sack's burst explosion (verified use: egg_sack_burst) */
extern RwRGBA egg_burst_colour_b AT_ABS(0x40f6e8);
extern Actor *egg_last_hatchling AT(0x40f700);        /* the latest hatchling egg_sack_burst made (verified store; use open) */

void egg_state_clear(void);                           /* 0x12f7d8 */
int egg_spawner_launch(Actor *spawner, int slot);     /* 0x12de40 */
int egg_spawner_pick(void);                           /* 0x12dfe0 */
void egg_spawner_init(Actor *spawner);                /* 0x12e078 */
void egg_spawner_manager(void);                       /* 0x12e0f8 */
void egg_spawner_update(Actor *spawner);              /* 0x12e220 */
int egg_spawner_message(Actor *spawner, Actor *sender, int message, int *data);   /* 0x12e440 */
void egg_list_clear(void);                            /* 0x12e4c0 */
void egg_sack_init(Actor *sack);                      /* 0x12e5a8 */
void egg_hatchling_delete(Actor *hatchling);          /* 0x12e578 */
void egg_sack_fall(Actor *sack);                      /* 0x12e660 */
int egg_sack_slot(Actor *sack);                       /* 0x12e808 */
void egg_sack_burst(Actor *sack);                     /* 0x12e840 */
void egg_sack_update(Actor *sack);                    /* 0x12f118 */
int egg_sacks_done(void);                             /* 0x12f1d0 */
void egg_sack_drop_one(Actor *sack, RwV3d *spot);     /* 0x12f228 */
RwV3d *egg_sack_find_spot(RwV3d *out, RwV3d *centre, int reset, float scale);   /* 0x12f3c0 */
void egg_sacks_drop(void);                            /* 0x12f528 */
int egg_sack_message(Actor *sack, Actor *sender, int message, int *data);   /* 0x12f740 */

#endif
