/* npc.h: the character (NPC) actor and its update machine (src/npc_*).
 * An Npc is an Actor, then its data block from +0x168. Offsets are from
 * the disassembly (verified); the roles are inferred from use unless
 * marked. npc_update 0x135958 is one function in the original whose
 * switch cases the export split into npc_state_idle, npc_state_oneshot,
 * npc_advance_script_list, npc_wait_step and npc_state_talk. */
#ifndef NPC_H
#define NPC_H
#include "rlh.h"
#include "sound.h"
#include "actor.h"
#include "anim.h"
#include "path.h"
#include "gameplay.h"
#include "script.h"

/* The stat block at Npc +0x268 (npc_init_stats fills it; its other fields
 * are named there). Only the fields these functions read. */
typedef struct NpcStats {
    unsigned short start_health; /* +0x00 npc_init_stats copies the spawn's value here; state 0x1b restores it as health (verified) */
    unsigned short field_02;     /* +0x02 npc_serialize loads it from the low half of Npc.field_184 (verified; meaning open) */
    float walk_speed;            /* +0x04 actor_step_walk_clip's speed (verified use) */
    float run_speed;             /* +0x08 actor_step_run_clip's speed (verified use) */
    char unknown_0c[0x04];
    float turn_rate;             /* +0x10 the turn functions' rate (verified use) */
    unsigned int near_range;     /* +0x14 npc_target_in_range's reach, as a float (inferred) */
    int field_18;                /* +0x18 npc_init_stats copies the type record's word +0x18 here (verified copy; meaning open) */
    unsigned int far_range;      /* +0x1c scaled by the target's answer to message 0x39 (inferred) */
    float field_20;              /* +0x20 npc_init_stats copies the spawn record's float +0x20 here (verified copy; meaning open) */
} NpcStats;

/* A shot's row (npc_state_shoot): the clip to play, then the two frames that fire (low byte, next byte). */
typedef struct NpcShootRow {
    int clip;                    /* +0x00 (verified) */
    unsigned int frames;         /* +0x04 byte 0 and byte 1: the frames a shot is fired on (verified) */
} NpcShootRow;

typedef struct Npc {
    Actor actor;
    char unknown_pad[0x168 - sizeof(Actor)];   /* a negative size here means Actor grew past +0x168 */
    int model;                   /* +0x168 the model group npc_init gives actor_change_model (verified) */
    char unknown_16c[0x08];
    int kind;                    /* +0x174 20 (0x14): a flag of the first update sets (verified use; meaning open) */
    char unknown_178[0x04];
    int field_17c;               /* +0x17c saved by npc_serialize (open) */
    int field_180;               /* +0x180 saved; its low half goes to the stat block's first short on load (verified; meaning open) */
    int field_184;               /* +0x184 saved; its low half goes to the stat block's second short (verified; meaning open) */
    char unknown_188[0x04];
    int route_goal;              /* +0x18c path node index it routes to; -1 none (verified: npc_idle) */
    int pending_item;            /* +0x190 declared item index to take; -1 none (verified: npc_update) */
    int field_194;               /* +0x194 saved; goes to the stat block's near range (verified; meaning open) */
    int field_198;               /* +0x198 saved; goes to the stat block's far range (verified; meaning open) */
    unsigned int hit_colour;     /* +0x19c packed 0x00RRGGBB: npc_message's hit sparks (verified use; role inferred) */
    char unknown_1a0[0x04];
    float answer_74;             /* +0x1a4 answered to message 0x74 (verified) */
    char unknown_1a8[0x0c];
    void *script;                /* +0x1b4 script action list; 0 none (verified) */
    int script_count;            /* +0x1b8 (verified: script_run_actions arg) */
    int script_cursor;           /* +0x1bc (verified: passed by address) */
    int script_mask;             /* +0x1c0 (verified) */
    struct NpcShootRow *shoot_row; /* +0x1c4 the current shot's row: clip and the frames it fires on; 0 none (verified use: npc_state_shoot) */
    float field_1c8;             /* +0x1c8 npc_init sets 1.0 (open) */
    char unknown_1cc[0x04];
    float step_radius;           /* +0x1d0 the radius or distance the move states pass (verified use) */
    int held_type;               /* +0x1d4 the held item's type (+0x24), set by npc_hold_item (verified) */
    int variant_hold;            /* +0x1d8 nonzero: no idle variant is rolled (verified use). A state command (14) stores an actor here, 0 if it has no health, so it is an Actor pointer (verified store; npc_change_state) */
    Actor *weapon;               /* +0x1dc held gun actor; 0 none (verified use) */
    Actor *forward_to;           /* +0x1e0 message 0x33 is passed on to it; set by message 0x32 (verified use) */
    Actor *notify;               /* +0x1e4 actor told (message 1) when a scripted clip ends (inferred) */
    float timer;                 /* +0x1e8 seconds (counts down by FRAME_TIME; negative counts up by 1) (verified) */
    int wait_trigger;            /* +0x1ec trigger that ends the wait step; 0 none (verified) */
    int wait_arg;                /* +0x1f0 set by messages 0x38 and 0x3c; its bit 2 stops message 0x89 (verified use; meaning open) */
    int goal_node;               /* +0x1f4 path node index for path_follow_step (verified use) */
    int last_damage_type;        /* +0x1f8 the type (second word) of the last hit, message 10; message 0x83 compares it (verified) */
    char unknown_1fc[0x0c];
    int update_trigger;          /* +0x208 trigger that must be set for it to update (verified: trigger_get) */
    int field_20c;               /* +0x20c saved by npc_serialize (open) */
    int field_210;               /* +0x210 saved (open) */
    int field_214;               /* +0x214 saved (open) */
    int field_218;               /* +0x218 nonzero: when the downed state ends it goes to 0x1b (open) */
    int arm_state;               /* +0x21c nonzero stops it looking for targets; 2 -> 3 around the gun's raise (inferred) */
    int hold_idle;               /* +0x220 nonzero turns idle (4) into 0x21 (open) */
    char unknown_224[0x04];
    int voice;                   /* +0x228 sound / voice handle; -1 none (verified use) */
    int field_22c;               /* +0x22c message 0x44 stores its data here; set, a 0 sends state 4 (verified use; meaning open) */
    float stuck_timer;           /* +0x230 seconds stuck against a wall (flags2 0x100000) while engaging; counts down by FRAME_TIME otherwise (verified use: npc_engage_armed) */
    char unknown_234[0x34];
    NpcStats *stats;             /* +0x268 (verified: npc_init_stats) */
    short health;                /* +0x26c (verified) */
    short unknown_26e;
    int state;                   /* +0x270 NPC state (the port's prologue-rules.md) */
    int state_return;            /* +0x274 the state a one-shot or wait goes back to (verified) */
    char unknown_278[0x04];
    Actor *target;               /* +0x27c (verified) */
    RwV3d move_target;           /* +0x280 point a move state walks to (verified) */
    char unknown_28c[0x04];
    int field_290;               /* +0x290 cleared by npc_engage_armed when it has line of sight (open) */
    int patrol_target;           /* +0x294 index of the node a patrol moves to (verified: path_node_run_actions) */
} Npc;

/* The line being spoken (0x2b7978): its handle, and who speaks it. */
typedef struct TalkLine {
    int handle;                  /* +0x00 the voice line's handle; 0 none (verified) */
    char unknown_04[0x0c];
    Actor *speaker;              /* +0x10 (verified) */
    int active;                  /* +0x14 nonzero while the speaker plays it (verified use) */
    float volume;                /* +0x18 set from a talk message's data (verified use; meaning inferred) */
    char unknown_1c[0x04];
} TalkLine;
extern TalkLine talk_line AT(0x2b7978);
extern int npc_alert_flag AT(0x4111d0);   /* message 0x18 stores its first data word here (verified store; meaning open) */
extern int npc_dying_step AT(0x40f708);   /* 0 then 1 then game_over_set (verified use in npc_update state 0x1d; meaning open) */

/* The character type records: (type, record) pairs ended by a zero type
 * (verified: npc_type_stats). */
typedef struct NpcTypeEntry { int type; char *record; } NpcTypeEntry;
extern NpcTypeEntry npc_type_table[] AT(0x2b78b8);
extern char npc_default_type_record[] AT(0x412940);   /* what npc_type_stats returns for an unknown type */
extern NpcClipRow npc_armed_clip_table[] AT(0x2b8238);   /* the armed characters' clips, in the layout of npc_clip_table (inferred) */

/* What a state command (npc_change_state's second argument) holds; the
 * rest of it is open. */
typedef struct NpcCommand {
    char unknown_00[0x0c];
    int state;                   /* +0x0c the state wanted (verified) */
    char weapon_type[0x04];      /* +0x10 a word: the weapon type to draw, 0 puts it away (inferred from the
                                  * player's command word at the same offset, which player_change_state reads,
                                  * verified there; message 0x87 writes 0 and no character function reads it) */
    int actor_index;             /* +0x14 declared actor index for state 0xe; -1 none (verified) */
    float radius;                /* +0x18 state 0xe: the distance to keep; must be above 0 (verified) */
} NpcCommand;

/* Per-model hold frames (0x365140, 0xc0 bytes each, indexed by the
 * animation record's model group): the first 0x40 bytes are a matrix whose
 * rows are the held item's axes and position in the hand joint (verified:
 * npc_hold_item). */
typedef struct HeldFrame {
    RwMatrix matrix;             /* +0x00 (verified use) */
    char unknown_40[0x80];
} HeldFrame;
extern HeldFrame held_frames[] AT(0x365140);

/* The same table seen from its record start (0xc0 bytes each from 0x3650c0, indexed by the actor's model group at +0xd4): the hold matrix
 * is at +0x80 (held_frames[model] = this + 0x80), and a word at +0x54 says whether a joint's world matrix is used as is
 * (verified: actor_spawn_gib_burst; the rest open). */
typedef struct ModelHoldRecord {
    char unknown_00[0x54];
    int joint_is_world;          /* +0x54 nonzero: a joint of this model gives its world matrix (RwFrameGetLTM) as is, else its local position goes through the hold matrix (verified use; role inferred) */
    char unknown_58[0x28];
    RwMatrix hold;               /* +0x80 the hold matrix (rows right, up, at, position; verified use) */
} ModelHoldRecord;
extern ModelHoldRecord model_hold_records[] AT(0x3650c0);

#include "fine_move.h"

/* Callees outside this batch. */
void player_build_input(Actor *actor);                             /* 0x198098: stored as the pre-update hook */
void npc_arm_on_first_update(Actor *actor);                        /* 0x131860 */
void npc_arm_on_first_update_alt(Actor *actor);                    /* 0x1319b0 */
void npc_delete_with_weapon(Actor *actor);                         /* 0x131ae0 */
void npc_held_items_follow_hand(Actor *actor);                     /* 0x131700 */
NpcClipEntry *npc_type_clip_entry(int type, NpcClipRow *table, int unused, unsigned int index);   /* 0x130d80 */
void npc_init_stats(Actor *actor, char *type_record, char *spawn_record);   /* 0x130f58 */
void body_use_joint_sphere(Actor *actor);                          /* 0x1a7858 */
void npc_take_pending_item(Actor *actor);                          /* 0x1317c0 */
Actor *actor_of_kind_type(int kind, int type);                     /* 0x192cc0 */
void actor_give_control(Actor *actor, Actor *target);             /* 0x192398: takes control from `actor`, gives it to `target` (0: the first kind 5 type 1 actor) (verified: its definition) */
int npc_talk_clip(Actor *actor);                                   /* 0x130fb0 */
int npc_clip_interruptible(Actor *actor);   /* 0x130bc8 */
void npc_start_clip_unless_playing(Actor *actor, int clip, int mode);   /* 0x130dd0 */
int npc_roll_idle_variant(Actor *actor);                           /* 0x130e20 */
int npc_idle_clip(Actor *actor);                                   /* 0x134108 */
int npc_look_for_target(Actor *actor, int a1);                     /* 0x134298 */
int actor_follow_step(Actor *actor, int a1);                       /* 0x19a2c0 */
void body_use_cylinder(Actor *actor);                              /* 0x1a78d0 */
int actor_play_and_turn(Actor *actor, int clip, float rate);       /* 0x198d20 */
void actor_play_and_back_step(Actor *actor, int clip, float speed); /* 0x198b08 */
void move_forward_step(Actor *actor, float step);                  /* 0x198748: adds step x the facing axis to the per-update velocity (+0xf0) */
void actor_slide_step(Actor *actor, float step);                   /* 0x198800: the same along the negated right axis */
void actor_play_and_slide(Actor *actor, int clip, float step);     /* 0x198920 */
void move_blend(Actor *actor, float from, float to, float t, int clip, int arg);   /* 0x198a38 */
int actor_turn_flat(Actor *actor, RwV3d *point, int away, float radians);   /* 0x18c580: yaw-only turn by up to `radians` toward the point (away: the opposite way); 1 when it reaches it (verified) */
int actor_turn_full(Actor *actor, RwV3d *point, int away, float radians);   /* 0x18c8c0: full 3D turn by slerp; 1 when it reaches it (verified) */
int actor_face_point_full(Actor *actor, RwMatrix *out, RwV3d *direction);   /* 0x18c460 */
int actor_turn_dispatch(Actor *actor, RwV3d *point, int away, float radians);   /* 0x18cb00: actor_turn_flat (turn_mode bit 0) or actor_turn_full; takes actor_turn_flat's arguments */
void actor_aim_at_target(Actor *actor, Actor *target, int upper);  /* 0x196ae8 */
int anim_aim_pose(AnimState *anim, RwV3d *from, RwV3d *forward, RwV3d *to);   /* 0x19d088: 0 when the aim is out of reach (flags2 bit 0x4000000 set then; args inferred from actor_aim_at_target) */
void actor_speed_scale_add(Actor *actor, void *target, float speed);   /* 0x198f98: raises the speed ramp (+0x2a0). target: every caller passes its own target (a point, or path_step_run's path node) in a1, which the callee never reads (verified 2026-11-09: the five callers' words and the callee's) */
int actor_back_away_step(Actor *actor, RwV3d *point, float distance);   /* 0x199808: backs away from the point with the backstep clip (0x2b) until `distance`; 1 when far enough */
int actor_strafe_around(Actor *actor, Actor *target, float radius, int a3);   /* 0x19a110 */
int npc_state_shoot(Actor *actor);                                 /* 0x1343c8 */
void npc_engage_unarmed(Actor *actor);                              /* 0x1352a8 */
void npc_engage_armed(Actor *actor);                                /* 0x134be8 */
int npc_state_reload(Actor *actor);                                /* 0x1357a0 */
int npc_state_keep_away(Actor *actor);                             /* 0x135540 */
int npc_state_crouch(Actor *actor);                                /* 0x1356d0 */
void npc_state_melee(Actor *actor);                                 /* 0x135008 */

int npc_muzzle_position(Actor *actor, int which, RwV3d *out);     /* 0x134310: the gun's muzzle (0 or 1); 0 when it has none (args inferred from npc_state_shoot) */

/* The follow distances (gp-relative floats, read from the ELF: 3, 2, 6, 5; roles inferred from actor_follow_step). */
extern float follow_move_on_distance AT(0x410168);   /* 3.0: nearer than this, the follower moves only while already moving */
extern float follow_stand_distance AT(0x41016c);     /* 2.0: the least distance it stands from the leader (or the radii summed) */
extern float follow_run_distance AT(0x410170);       /* 6.0: from this far it always runs (npc_engage_armed compares against it) */
extern float follow_walk_distance AT(0x410174);      /* 5.0: nearer than this it walks; up to follow_run_distance it runs only if already running fast */
void get_follow_distance(float *a, float *b, float *c, float *d);   /* 0x19a7a8: reads back four stored follow distances (verified: the third is the one npc_engage_armed compares) */

/* This batch. */
int npc_held_item_offset(Actor *actor, Actor *item, float *position, float *rotation);   /* 0x1310d8 */
int npc_hold_item(Actor *actor, Actor *item, int joint);           /* 0x131318 */
int npc_hand_position(Actor *actor, int hand, RwV3d *out);     /* 0x130eb8: the world position of the hand joint (hand 1: joint 11, 2: joint 12, else 3) into out; 1 when the joint exists, else the actor's position and 0 (verified) */
char *npc_type_stats(int type);                                    /* 0x131828 */
void npc_init(Actor *actor);                                       /* 0x131b18 */
void npc_contact(Actor *actor);                                    /* 0x131c90 */
void npc_delete(Actor *actor);                                     /* 0x131c98 */
void npc_free(Actor *actor);                                       /* 0x131d08 */
int npc_serialize(Actor *actor, int mode, char *buffer);           /* 0x131d28 */
void npc_remote_move_state(Actor *actor, unsigned int bits);       /* 0x131ef8 */
void npc_remote_input(Actor *actor, unsigned int bits);            /* 0x131fb8 */
int npc_posed_state_clip(int state);                               /* 0x132398 */
void npc_change_state(Actor *actor, NpcCommand *command);          /* 0x1323e0 */
int npc_step_aside_clear(Actor *actor, RwV3d *point);              /* 0x1326f0 */
int npc_choose_step_aside(Actor *actor, Actor *other);          /* 0x1327a8 */
extern int npc_hit_clips[4] AT(0x2b8288);   /* the hit clip for each side the attacker is on (npc_hit_clip; verified use, values open) */
int npc_hit_clip(Actor *actor, Actor *attacker);                /* 0x132320: the clip to play when hit by attacker */
int npc_take_item(Actor *actor, Actor *giver);                   /* 0x131630 */
int npc_message(Actor *actor, Actor *sender, int message, int data, void *reply);   /* 0x132c78 */
int npc_set_target(Actor *actor, Actor *target);                   /* 0x134180 */
void npc_idle(Actor *actor);                                       /* 0x134848 */
int npc_target_in_range(Actor *actor, Actor *target);              /* 0x134970 */
void npc_set_state(Actor *actor, int state);                       /* 0x135520 */
int npc_distance_at_least(Actor *actor, Actor *other, float distance);   /* 0x135828 */
void npc_update(Actor *actor);                                     /* 0x135958 */

#endif
