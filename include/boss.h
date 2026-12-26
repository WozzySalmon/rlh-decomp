/* boss.h: the boss fights' shared records and globals (boss57, boss5e ...).
 * Offsets are from the disassembly (verified) unless marked. */
#ifndef BOSS_H
#define BOSS_H
#include "rlh.h"
#include "actor.h"
#include "actor_kind.h"
#include "path.h"

/* A boss ambush point: an actor of kind 0x38 (kind_lists[0x38]) whose own
 * record, past the Actor, holds a type (4 for the boss's ambush point), a
 * path-node index and the node it resolves to (boss_find_ambush). */
typedef struct BossAmbushPoint {
    Actor actor;
    char unknown_168[0x14];      /* +0x168 declaration words 0 to 4; no function reads them (verified: no use found) */
    int type;                    /* +0x17c 4: the boss ambush point (verified) */
    float wait_min;              /* +0x180 AmbushPointData.wait_min */
    float wait_max;              /* +0x184 AmbushPointData.wait_max */
    float sight_range;           /* +0x188 AmbushPointData.sight_range */
    int node_index;              /* +0x18c path node index; -1 none (verified) */
    char unknown_190[0x04];      /* +0x190 declaration word 10; no function reads it (verified: no use found) */
    PathNode *node;              /* +0x194 the node, resolved by boss_find_ambush (verified) */
} BossAmbushPoint;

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
extern Actor *boss5e_owner AT(0x411164);         /* the boss's Actor.owner at its first update: told message 114 (phase 0; phase 3 tells the current owner) (verified; role inferred) */
extern RwV3d boss5e_start_pos AT(0x411810);      /* the boss's position at its first update: phase 2 runs back to it (verified) */
extern unsigned int boss5e_last_state AT(0x411128);       /* the state boss5e_update saw last in phase 1 (verified) */
extern int boss5e_countdown AT(0x40f5a8);        /* attacks phase 1 waits for before phase 2: set to 1 in phase 0, counted down when state 0x8000001 ends (verified) */

extern int boss5c_hits AT(0x411148);             /* attacks (state 0x8000001 endings) seen in phase 6; three end the phase (verified) */
extern float boss5c_glow_timer AT(0x41114c);     /* seconds phase 8 keeps away from the player (verified) */
extern float boss5c_pause_timer AT(0x411150);    /* seconds phase 5 waits (verified) */
extern int boss5c_last_state AT(0x411154);       /* the state boss5c_update saw last in phase 6 (verified) */
extern float boss5c_timer AT(0x411168);          /* seconds left in phases 2 and 3 (verified) */

/* Globals of boss_state_reset; roles open unless said (verified: the addresses and that it clears them). */
extern float boss58_point_x AT(0x40f590);       /* boss58's saved point, x (verified: boss58_phase_hide; role open) */
extern float boss58_point_y AT(0x40f594);       /* y (verified; role open) */
extern float boss58_point_z AT(0x40f598);       /* z (verified; role open) */
extern Actor *boss58_weapon AT(0x40f59c);       /* boss 0x58's gun: boss58_arm creates it, boss58_fire fires it, boss_state_reset clears it (verified uses) */
extern int boss58_shots AT(0x40f5a0);           /* used by boss58_fire and boss58_phase_attack (verified; role open) */
extern void *boss5a_egg_sack AT(0x40f570);      /* the first actor of kind 0x48, found by boss5a_update, which tells it to start (verified; a pointer to a type of its own, not Actor, by the order of its loads) */
extern int boss5a_flag AT(0x40f5d4);            /* read and written by boss5a_update (verified; role open) */
extern RwV3d boss_reset_point AT(0x411820);     /* cleared by boss_state_reset and nowhere else (verified; role open) */
extern int boss_bfg_started AT(0x40f5ac);       /* set to 1 by boss_bfg_behaviour's first update; cleared on reset (verified) */
extern Actor *boss_shield AT(0x40f5b8);         /* the BFG boss's shield actor; boss_find_shield stores it (verified) */

/* Globals of boss_bfg_phase3. */
extern float boss_bfg_timer AT(0x411138);       /* seconds the BFG boss waits between phase 3 states: counted down by 1/30 each update (verified; role inferred) */
extern float boss_bfg_run_timer AT(0x41113c);   /* seconds state 22 may keep running toward the target (verified; role inferred) */
extern int boss_bfg_move_mode AT(0x411140);     /* 2 or 3, sent to the weapon as message 141's data; state 17 picks the clip by it (verified; role inferred) */
extern int boss_bfg_clip_repeats AT(0x411144);  /* times the attack clip repeats: set from the weapon's data word 25 or 32 (verified; role inferred) */
extern Actor *boss_bfg_target AT(0x40f5b0);     /* the actor the BFG boss moves toward and turns to; the player by default (verified; role inferred) */
/* Globals of boss_bfg_phase1 and boss_bfg_phase2; roles inferred from the uses, addresses verified. */
extern float boss_bfg_side AT(0x40f5bc);            /* phase 1: +1 or -1, the side the boss sweeps its aim to (chosen when the weapon fires; scales the turn in state 19) */
extern float boss_bfg2_move_timer AT(0x40f5c0);     /* phase 2: seconds until the boss picks a new place to go; counted down by 1/30 each update, set to 5 or 10 */
extern float boss_bfg2_phase_timer AT(0x40f5c4);    /* phase 2: seconds the phase's attack part lasts (30 at the start, 10 on the retreat); counted down by 1/30 */
extern float boss_bfg2_run_timer AT(0x40f5c8);      /* phase 2: seconds state 22 may keep running toward the target; set to 2 */
extern int boss_bfg2_repeats AT(0x40f5cc);          /* phase 2: times the attack clip repeats: the weapon's data word 11 or 25 */
extern int boss_bfg2_health_floor AT(0x40f5d0);     /* phase 2: the health under which the attack part ends: the health at its start minus 1500 */
extern int boss_bfg2_aim_mode AT(0x411134);         /* phase 2: 1 or 2 (random), sent to the weapon as message 141's data; state 17 picks the clip by it */
extern Actor *boss_nearest_target AT(0x40f56c); /* the nearest candidate target; boss_pick_nearest_target stores it (verified; role inferred) */

/* Globals of boss5a_update; roles inferred from the uses. */
extern int boss5a_started AT(0x40f5a4);         /* set to 1 by the first update that reaches the stage 1 code (verified) */
extern float boss5a_timer AT(0x41111c);         /* seconds a phase waits: 2 on running, 3 in states 6 and 12, counted down by 1/30 (verified; role inferred) */
extern int boss5a_hit AT(0x411120);             /* 1 once a swing has hit the player (states 5 and 10), cleared when a new run or turn starts (verified; role inferred) */
extern float boss5a_last_distance AT(0x411124); /* the flat distance to the player at the previous update (verified; role inferred) */

/* VU0 helpers of the boss code: the vector is worked on in place in memory, 16-byte aligned, with no copy
 * (the form boss58_fire, boss58_retreat_contact_bounce and boss_move_toward_target use; verified in their words). */
static __inline__ void boss_vu0_normalize_in_place(RwV3d *v)
{
    __asm__ __volatile__(
        "lqc2 $vf5, 0(%0)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vrsqrt Q, $vf0w, $vf4x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf5, $vf5, Q\n\t"
        "vnop\n\t"
        "sqc2 $vf5, 0(%0)"
        : : "r"(v));
}

static __inline__ float boss_vu0_length_in_place(RwV3d *v)
{
    float r;
    __asm__ __volatile__(
        "lqc2 $vf5, 0(%1)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 $2, $vi22\n\t"
        "mtc1 $2, %0"
        : "=f"(r) : "r"(v) : "$2");
    return r;
}

/* The distance from *a to *b on VU0, both 16-byte aligned vectors, with no copy (boss_move_toward_target; verified). */
static __inline__ float boss_vu0_distance_in_place(RwV3d *a, RwV3d *b)
{
    float r;
    __asm__ __volatile__(
        "lqc2 $vf4, 0(%1)\n\t"
        "lqc2 $vf5, 0(%2)\n\t"
        "vsub.xyz $vf5, $vf5, $vf4\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 $2, $vi22\n\t"
        "mtc1 $2, %0"
        : "=f"(r) : "r"(a), "r"(b) : "$2");
    return r;
}

/* maths.h's vu0_vec3_length with the result moved through v0 ($2), as boss58_retreat_contact_bounce does (verified in its words; the copy
 * into an aligned temporary is the original's). */
static __inline__ float boss_vu0_vec3_length(RwV3d *v)
{
    float t[4] __attribute__((aligned(16)));
    float r;

    t[0] = v->x; t[1] = v->y; t[2] = v->z;   /* t[3] is never written */
    __asm__ __volatile__(
        "lqc2 $vf5, 0(%1)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 $2, $vi22\n\t"
        "mtc1 $2, %0"
        : "=f"(r) : "r"(t) : "$2");
    return r;
}

/* The boss's own data block at actor +0x168, only the word this function reads. */
typedef struct BossData {
    int template_model;          /* +0x00 (+0x168) Creature.template_model */
    int section;                 /* +0x04 (+0x16c) Creature.section */
    unsigned int life_flags;     /* +0x08 (+0x170) Creature.life_flags */
    int template_type;           /* +0x0c (+0x174) Creature.template_type */
    int spawner;                 /* +0x10 (+0x178) Creature.spawner */
    int start_health;            /* +0x14 (+0x17c) Creature.spawn_health */
    unsigned int max_health;     /* +0x18 (+0x180) Creature.max_health */
    int armor_value;             /* +0x1c (+0x184) Creature.armor_value */
    float sight;                 /* +0x20 (+0x188) Creature.view_angle */
    int route_index;             /* +0x24 (+0x18c) Creature.route_index */
    int weapon_decl;             /* +0x28 (+0x190) Creature.weapon_decl */
    unsigned int near_range;     /* +0x2c (+0x194) Creature.near_range */
    unsigned int far_range;      /* +0x30 (+0x198) Creature.far_range */
    unsigned int spray_colour;   /* +0x34 (+0x19c) Creature.spray_colour */
    int shadow_type;             /* +0x38 (+0x1a0) Creature.shadow_type */
    float mass;                  /* +0x3c (+0x1a4) Creature.mass */
    int death_effect;            /* +0x40 (+0x1a8) Creature.death_effect */
    int burst_effect;            /* +0x44 (+0x1ac) Creature.burst_effect */
    int swap_model;              /* +0x48 (+0x1b0) Creature.swap_model */
    void *actions;               /* +0x4c (+0x1b4) Creature.actions */
    int actions_count;           /* +0x50 (+0x1b8) Creature.actions_count */
    int actions_cursor;          /* +0x54 (+0x1bc) Creature.actions_cursor */
    int actions_mask;            /* +0x58 (+0x1c0) Creature.actions_mask */
    AttackRecord *attack;        /* +0x5c (+0x1c4) Creature.attack */
    char unknown_60[0x04];       /* +0x60 not read here */
    float stun_buildup;          /* +0x64 (+0x1cc) Creature.stun_buildup */
    float move_range;            /* +0x68 (+0x1d0) Creature.move_range */
    int weapon_type;             /* +0x6c (+0x1d4) Creature.weapon_type */
    Actor *watched;              /* +0x70 (+0x1d8) Creature.watched */
    Actor *weapon;               /* +0x74 (+0x1dc) Creature.weapon */
    Actor *listener;             /* +0x78 (+0x1e0) Creature.listener */
    Actor *held_item;            /* +0x7c (+0x1e4) Creature.held_item */
    float trigger_wait;          /* +0x80 (+0x1e8) Creature.trigger_wait */
    int hold_trigger;            /* +0x84 (+0x1ec) Creature.hold_trigger */
    int hold_flags;              /* +0x88 (+0x1f0) Creature.hold_flags */
    int route_mode;              /* +0x8c (+0x1f4) Creature.route_mode */
    int last_hit_type;           /* +0x90 (+0x1f8) Creature.last_hit_type */
    char unknown_94[0x08];       /* +0x94 not read here */
    int voice_handle;            /* +0x9c (+0x204) Creature.voice_handle */
    int enable_flag;             /* +0xa0 (+0x208) Creature.enable_flag */
    float gun_damage_scale;      /* +0xa4 (+0x20c) Creature.gun_damage_scale */
    int voice_line_0;            /* +0xa8 (+0x210) Creature.voice_line_0 */
    int voice_line_1;            /* +0xac (+0x214) Creature.voice_line_1 */
    int voice_line_2;            /* +0xb0 (+0x218) Creature.voice_line_2 */
    int regen_percent;           /* +0xb4 (+0x21c) Creature.regen_percent */
    int regen_amount;            /* +0xb8 (+0x220) Creature.regen_amount */
    int down_duration;           /* +0xbc (+0x224) Creature.down_duration */
    int down_hit_duration;       /* +0xc0 (+0x228) Creature.down_hit_duration */
    int always_update;           /* +0xc4 (+0x22c) Creature.always_update */
    int formation_index;         /* +0xc8 (+0x230) Creature.formation_index */
    int gibbed;                  /* +0xcc (+0x234) Creature.gibbed */
    unsigned int ai_flags;       /* +0xd0 (+0x238) Creature.ai_flags */
    int partner;                 /* +0xd4 (+0x23c) Creature.state_data */
    int knockdown_health;        /* +0xd8 (+0x240) Creature.knockdown_health */
    float down_timer;            /* +0xdc (+0x244) Creature.down_timer */
    float state_timer;           /* +0xe0 (+0x248) Creature.state_timer */
    AiRecord *ai;                /* +0xe4 (+0x24c) Creature.ai */
    float cooldown;              /* +0xe8 (+0x250) Creature.cooldown */
    Actor *ambush_target;        /* +0xec (+0x254) Creature.ambush_target */
    int phase;                   /* +0xf0 */
} BossData;

/* The distance between two points on VU0, through the caller's own slots s0, s1 and the aligned block t. */
static __inline__ float distance_slots(RwV3d *frame_a, RwV3d *frame_b, RwV3d *s0, RwV3d *s1, float *t)
{
    float *tb = t + 4;
    float r;
    int q;   /* the root's bits on their way to the FPU: an output tied to t ("1"(t)), so cfc2 writes into t's own
                register as the original does (a separate early-clobber output took another register; a read-write
                operand on t made GCC 2.9's reload fail in the normal build when the header text above it changed,
                2026-11-09) */

    s0->x = frame_a->x; s0->y = frame_a->y; s0->z = frame_a->z;
    s1->x = frame_b->x; s1->y = frame_b->y; s1->z = frame_b->z;
    t[0] = s0->x; t[1] = s0->y; t[2] = s0->z;
    t[4] = s1->x; t[5] = s1->y; t[6] = s1->z;
    __asm__ __volatile__(
        "lqc2 $vf4, 0(%1)\n\t"
        "lqc2 $vf5, 0(%3)\n\t"
        "vsub.xyz $vf5, $vf5, $vf4\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 %1, $vi22\n\t"
        "mtc1 %1, %0"
        : "=f"(r), "=r"(q) : "1"(t), "r"(tb) : "memory");
    return r;
}

#endif
