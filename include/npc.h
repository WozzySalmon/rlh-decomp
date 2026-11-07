/* npc.h: the character (NPC) actor and its update machine (src/npc_*).
 * An Npc is an Actor, then its data block from +0x168. Offsets are from
 * the disassembly (verified); the roles are inferred from use unless
 * marked. npc_update 0x135958 is one function in the original whose
 * switch cases the export split into npc_state_idle, npc_state_oneshot,
 * npc_advance_script_list, npc_wait_step and npc_state_talk. */
#ifndef NPC_H
#define NPC_H
#include "rlh.h"
#include "actor.h"
#include "anim.h"
#include "path.h"
#include "gameplay.h"
#include "script.h"

/* The stat block at Npc +0x268 (npc_init_stats fills it; its other fields
 * are named there). Only the fields these functions read. */
typedef struct NpcStats {
    unsigned short start_health; /* +0x00 npc_init_stats copies the spawn's value here; state 0x1b restores it as health (verified) */
    char unknown_02[0x02];
    float walk_speed;            /* +0x04 actor_step_walk_clip's speed (verified use) */
    float run_speed;             /* +0x08 actor_step_run_clip's speed (verified use) */
    char unknown_0c[0x04];
    float turn_rate;             /* +0x10 the turn functions' rate (verified use) */
    unsigned int near_range;     /* +0x14 npc_target_in_range's reach, as a float (inferred) */
    char unknown_18[0x04];
    unsigned int far_range;      /* +0x1c scaled by the target's answer to message 0x39 (inferred) */
    char unknown_20[0x04];
} NpcStats;

typedef struct Npc {
    Actor actor;
    char unknown_pad[0x168 - sizeof(Actor)];   /* a negative size here means Actor grew past +0x168 */
    char unknown_168[0x0c];
    int kind;                    /* +0x174 20 (0x14): a flag of the first update sets (verified use; meaning open) */
    char unknown_178[0x14];
    int route_goal;              /* +0x18c path node index it routes to; -1 none (verified: npc_idle) */
    int pending_item;            /* +0x190 declared item index to take; -1 none (verified: npc_update) */
    char unknown_194[0x20];
    void *script;                /* +0x1b4 script action list; 0 none (verified) */
    int script_count;            /* +0x1b8 (verified: script_run_actions arg) */
    int script_cursor;           /* +0x1bc (verified: passed by address) */
    int script_mask;             /* +0x1c0 (verified) */
    char unknown_1c4[0x0c];
    float step_radius;           /* +0x1d0 the radius or distance the move states pass (verified use) */
    char unknown_1d4[0x04];
    int variant_hold;            /* +0x1d8 nonzero: no idle variant is rolled (verified use; meaning open) */
    Actor *weapon;               /* +0x1dc held gun actor; 0 none (verified use) */
    char unknown_1e0[0x04];
    Actor *notify;               /* +0x1e4 actor told (message 1) when a scripted clip ends (inferred) */
    float timer;                 /* +0x1e8 seconds (counts down by FRAME_TIME; negative counts up by 1) (verified) */
    int wait_trigger;            /* +0x1ec trigger that ends the wait step; 0 none (verified) */
    char unknown_1f0[0x04];
    int goal_node;               /* +0x1f4 path node index for path_follow_step (verified use) */
    char unknown_1f8[0x10];
    int update_trigger;          /* +0x208 trigger that must be set for it to update (verified: trigger_get) */
    char unknown_20c[0x04];
    char unknown_210[0x08];
    int field_218;               /* +0x218 nonzero: when the downed state ends it goes to 0x1b (open) */
    int arm_state;               /* +0x21c nonzero stops it looking for targets; 2 -> 3 around the gun's raise (inferred) */
    int hold_idle;               /* +0x220 nonzero turns idle (4) into 0x21 (open) */
    char unknown_224[0x04];
    int voice;                   /* +0x228 sound / voice handle; -1 none (verified use) */
    char unknown_22c[0x3c];
    NpcStats *stats;             /* +0x268 (verified: npc_init_stats) */
    short health;                /* +0x26c (verified) */
    short unknown_26e;
    int state;                   /* +0x270 NPC state (the port's prologue-rules.md) */
    int state_return;            /* +0x274 the state a one-shot or wait goes back to (verified) */
    char unknown_278[0x04];
    Actor *target;               /* +0x27c (verified) */
    RwV3d move_target;           /* +0x280 point a move state walks to (verified) */
    char unknown_28c[0x08];
    int patrol_target;           /* +0x294 index of the node a patrol moves to (verified: path_node_run_actions) */
} Npc;

/* The line being spoken (0x2b7978): its handle, and who speaks it. */
typedef struct TalkLine {
    int handle;                  /* +0x00 the voice line's handle; 0 none (verified) */
    char unknown_04[0x0c];
    Actor *speaker;              /* +0x10 (verified) */
    int active;                  /* +0x14 nonzero while the speaker plays it (verified use) */
    char unknown_18[0x08];
} TalkLine;
extern TalkLine talk_line AT(0x2b7978);
extern int npc_dying_step AT(0x40f708);   /* 0 then 1 then game_over_set (verified use in npc_update state 0x1d; meaning open) */

/* Callees outside this batch. */
void npc_take_pending_item(Actor *actor);                          /* 0x1317c0 */
Actor *actor_of_kind_type(int kind, int type);                     /* 0x192cc0 */
void actor_give_control(Actor *actor, int a1);                     /* 0x192398 */
int npc_talk_clip(Actor *actor);                                   /* 0x130fb0 */
int npc_clip_interruptible(Actor *actor);                          /* 0x130bc8 */
void npc_start_clip_unless_playing(Actor *actor, int clip, int mode);   /* 0x130dd0 */
int npc_roll_idle_variant(Actor *actor);                           /* 0x130e20 */
int npc_idle_clip(Actor *actor);                                   /* 0x134108 */
int npc_look_for_target(Actor *actor, int a1);                     /* 0x134298 */
int actor_route_to_node(Actor *actor, int index);                  /* 0x194000 */
int actor_clip_frame(Actor *actor);                                /* 0x192110 */
int actor_clip_done(Actor *actor);                                 /* 0x1920e0 */
int actor_follow_step(Actor *actor, int a1);                       /* 0x19a2c0 */
float anim_clip_length(AnimState *anim);                         /* 0x19deb8: the playing clip's length in seconds (inferred from its use) */
int voice_over_is_playing(int handle);                             /* 0x155d50 */
int path_node_run_actions(Actor *actor, int node);                 /* 0x1c7598 */
void body_use_cylinder(Actor *actor);                              /* 0x1a78d0 */
void actor_step_walk_clip(Actor *actor, int clip, float speed);    /* 0x1988d8 (void: it ends in a tail call to move_forward_step) */
void actor_step_run_clip(Actor *actor, int clip, float speed);     /* 0x1989c8 */
int actor_play_and_turn_in_place(Actor *actor, int clip, float rate);   /* 0x198c50 */
int actor_play_and_turn_in_place_reverse(Actor *actor, int clip, float rate);   /* 0x198cb8 */
int actor_play_and_turn(Actor *actor, int clip, float rate);       /* 0x198d20 */
void actor_play_and_back_step(Actor *actor, int clip, float speed); /* 0x198b08 */
void move_forward_step(Actor *actor, float step);                  /* 0x198748: adds step x the facing axis to the per-update velocity (+0xf0) */
void actor_slide_step(Actor *actor, float step);                   /* 0x198800: the same along the negated right axis */
void actor_play_and_slide(Actor *actor, int clip, float step);     /* 0x198920 */
void move_blend(Actor *actor, float from, float to, float t, int clip, int arg);   /* 0x198a38 */
int actor_turn_at_rate(Actor *actor, RwV3d *point, int away, float degrees);   /* 0x198d88: 1 when the turn reaches the point (actor_turn_flat's result; args verified from the callee) */
int actor_turn_dispatch(Actor *actor, RwV3d *point, int away, float radians);   /* 0x18cb00: actor_turn_flat (turn_mode bit 0) or actor_turn_full; takes actor_turn_flat's arguments */
void actor_aim_at_target(Actor *actor, Actor *target, int upper);  /* 0x196ae8 */
int anim_aim_pose(AnimState *anim, RwV3d *from, RwV3d *forward, RwV3d *to);   /* 0x19d088: 0 when the aim is out of reach (flags2 bit 0x4000000 set then; args inferred from actor_aim_at_target) */
void flash_add(float strength, Actor *actor, RwV3d *at, unsigned char *colour);   /* 0x1bd520: colour is r, g, b, a (inferred from actor_aim_at_target) */
int actor_turn_toward_point(Actor *actor, RwV3d *point, int a2);   /* 0x198fe8 */
int path_step_walk(Actor *actor, RwV3d *point, float radius);      /* 0x199500 */
int actor_walk_until_distance(Actor *actor, RwV3d *point, float distance);   /* 0x199710 */
int actor_keep_away(Actor *actor, RwV3d *point, float distance);   /* 0x199408 */
int actor_close_in_on_target(Actor *actor, Actor *target, float a2, float a3, int a4);   /* 0x199b58 */
int actor_strafe_around(Actor *actor, Actor *target, float radius, int a3);   /* 0x19a110 */
int path_follow_step(Actor *actor, int node);                      /* 0x198dd8 */
int npc_state_shoot(Actor *actor);                                 /* 0x1343c8 */
int npc_engage_unarmed(Actor *actor);                              /* 0x1352a8 */
int npc_engage_armed(Actor *actor);                                /* 0x134be8 */
int npc_state_reload(Actor *actor);                                /* 0x1357a0 */
int npc_state_keep_away(Actor *actor);                             /* 0x135540 */
int npc_state_crouch(Actor *actor);                                /* 0x1356d0 */
int npc_state_melee(Actor *actor);                                 /* 0x135008 */

/* This batch. */
void npc_idle(Actor *actor);                                       /* 0x134848 */
int npc_target_in_range(Actor *actor, Actor *target);              /* 0x134970 */
void npc_set_state(Actor *actor, int state);                       /* 0x135520 */
int npc_distance_at_least(Actor *actor, Actor *other, float distance);   /* 0x135828 */
void npc_update(Actor *actor);                                     /* 0x135958 */

#endif
