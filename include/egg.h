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
    char unknown_168[0x14];
    int burst_effect;            /* +0x17c an effect id egg_sack_burst starts instead of its explosion when nonzero (verified use) */
    float burst_radius;          /* +0x180 the blast's radius, and the reach of its damage (verified use) */
    int burst_damage;            /* +0x184 the damage a burst does (hit type 4) to each actor within reach (verified use) */
    float scale;                 /* +0x188 egg_sack_init copies it to Actor.model_scale (verified; role inferred) */
    float gravity;               /* +0x18c multiplies 9.8 / 30 per update in egg_sack_fall; egg_sacks_drop divides by it (verified use) */
    char unknown_190[0x08];
    int hatch_count;             /* +0x198 hatchlings a burst makes at most (verified use) */
    int hatch_decl;              /* +0x19c declaration index of the creature the hatchlings are made from; negative none (verified use) */
    int hatch_limit;             /* +0x1a0 egg_hatchling_count the burst keeps below (verified use) */
    char unknown_1a4[0x08];
    int sound;                   /* +0x1ac the sound egg_sacks_drop starts (actor_play_sound's result; verified store, role inferred) */
    char unknown_1b0[0x04];
    float fall_speed;            /* +0x1b4 vertical speed, cleared when the drop starts and reduced by gravity each update (verified) */
    RwV3d start;                 /* +0x1b8 where the drop started (egg_sack_drop_one; verified store, use open) */
    float fall_time;             /* +0x1c4 seconds left to fall: set by egg_sacks_drop, 0.18 added by drop_one, 1/30 off each update (verified) */
    char unknown_1c8[0xa8];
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
extern float egg_drop_timer AT(0x4111c8);            /* ticked down by 1/30 each update of the first sack (verified; role open) */

extern unsigned char egg_burst_colour_a[4] AT(0x40f6e0);   /* the colours of a sack's burst explosion (verified use: egg_sack_burst) */
extern unsigned char egg_burst_colour_b[4] AT(0x40f6e8);
extern Actor *egg_last_hatchling AT(0x40f700);        /* the latest hatchling egg_sack_burst made (verified store; use open) */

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
