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

/* A character's state, Npc.state (+0x270, ACTOR_STATE). npc_update 0x135958
 * dispatches on it through the 46-entry table at 0x3f64a0, and the case for
 * each value is the step named below (verified: npc_update and the export's
 * npc_state_* functions). A name is that step's job, so a step whose purpose
 * is not certain is called after what it runs and the comment says so. */
#define NPC_STATE_NONE            0    /* no case: nothing updates; a posed clip holds its last frame (verified) */
#define NPC_STATE_WEAPON_POSE     1    /* the armed table's pose clip plays out, then the script list or idle (inferred) */
#define NPC_STATE_CROUCH          2    /* npc_state_crouch 0x1356d0: 3 s of clip 0x86, then idle (verified) */
#define NPC_STATE_KNOCKDOWN       3    /* the fall clip 0x6c; then lies dead or goes to NPC_STATE_DOWNED (verified) */
#define NPC_STATE_IDLE            4    /* npc_idle 0x134848 (verified) */
#define NPC_STATE_HIT             5    /* a hit reaction: the clip once as the one-shot, back to idle (verified) */
#define NPC_STATE_USE_7A          6    /* clip 0x7a once; message 1 to the notify actor at frame 0x14 (verified) */
#define NPC_STATE_USE_7B          7    /* clip 0x7b once; message 1 at frame 0x28 with data 0 (verified) */
#define NPC_STATE_USE_7B_ALT      8    /* clip 0x7b once; message 1 at frame 0x28 with data 1 (verified) */
#define NPC_STATE_USE_7D          9    /* clip 0x7d once; message 1 to the notify actor at frame 0x14 (verified) */
#define NPC_STATE_QUICK_TURN      11   /* clip 0x1b (27) while turning at the profile's rate, then idle (inferred) */
#define NPC_STATE_SCRIPT          13   /* the script action list runs and its end is handled (verified) */
#define NPC_STATE_SCRIPT_STEP     14   /* the script's next action runs (message 0x44 enters it) (verified) */
#define NPC_STATE_TURN_IN_PLACE   15   /* clip 0x12 (18) and a turn by +turn_rate each update (verified) */
#define NPC_STATE_TURN_BACK       16   /* clip 0x11 (17) and a turn by -turn_rate each update (verified) */
#define NPC_STATE_TURN_TO_TARGET  17   /* actor_turn_toward_point at the target, then idle (PAT_TurnToActor; verified) */
#define NPC_STATE_ONE_SHOT        18   /* npc_state_oneshot 0x135d8c: the clip plays out, back to state_return (verified) */
#define NPC_STATE_WAIT            19   /* npc_wait_step 0x1363ec: its timer or wait trigger ends it, back to state_return (verified) */
#define NPC_STATE_TALK            20   /* npc_state_talk 0x1364c4: until the voice line stops, back to state_return (verified) */
#define NPC_STATE_ARM_WEAPON      21   /* clip 0x3a (58); the gun's flags change at frame 20 and arm_state steps (inferred) */
#define NPC_STATE_ENGAGE          22   /* npc_engage_armed or npc_engage_unarmed (verified) */
#define NPC_STATE_SHOOT           23   /* npc_state_shoot 0x1343c8 (verified) */
#define NPC_STATE_MELEE           24   /* npc_state_melee 0x135008 (verified) */
#define NPC_STATE_RELOAD          25   /* npc_state_reload 0x1357a0; done: clip 0x37 and NPC_STATE_ENGAGE (verified) */
#define NPC_STATE_HOLD_POSE       26   /* held pose: clip 0x25 (37) loops, clip 0x26 (38) now and then (verified) */
#define NPC_STATE_DOWNED          27   /* down: lies until its timer; alone, health returns and get-up (verified) */
#define NPC_STATE_GET_UP          28   /* waits its timer, plays clip 0x22 (34 GET_UP), then idle (verified) */
#define NPC_STATE_DEAD            29   /* clip 0x6c then clip 0x13, then game_over_set (verified) */
#define NPC_STATE_BACK_STEP       31   /* actor_play_and_back_step with clip 0x2b (43) (verified) */
#define NPC_STATE_STRAFE          32   /* actor_strafe_around at the target, 20 units, then idle (verified) */
#define NPC_STATE_FOLLOW          33   /* actor_follow_step after the leader, then the idle case (verified) */
#define NPC_STATE_STEP_ASIDE      34   /* steps aside from Nick within 3 units (message 0x65; verified) */
#define NPC_STATE_ROUTE           35   /* path_follow_step along the route (verified) */
#define NPC_STATE_CLOSE_IN        36   /* actor_close_in_on_target at the target, then idle (verified) */
#define NPC_STATE_WALK            37   /* actor_step_walk_clip with clip 0x29 (41) (verified) */
#define NPC_STATE_WALK_TO_POINT   38   /* actor_walk_until_distance to move_target (verified) */
#define NPC_STATE_PATH_WALK       39   /* path_step_walk to move_target (verified) */
#define NPC_STATE_RUN             42   /* actor_step_run_clip with clip 0x2a (42) (verified) */
#define NPC_STATE_PATH_RUN        43   /* path_step_run to move_target (verified) */
#define NPC_STATE_KEEP_AWAY_POINT 44   /* actor_keep_away from move_target (verified) */
#define NPC_STATE_KEEP_AWAY       45   /* npc_state_keep_away 0x135540 from the target (verified) */
#define NPC_STATE_COUNT           46   /* the dispatch's bound: the state numbers run 0 to 45 (verified) */

/* What a state command asks for, in NpcCommand.state (+0x0c): the
 * ChangeActorState argument, not an Npc.state value. Each define names the
 * action npc_change_state 0x1323e0 carries out (verified: its cases). */
#define NPC_CMD_WEAPON_POSE      1    /* the armed pose clip once, NPC_STATE_WEAPON_POSE */
#define NPC_CMD_DIE              0xb  /* health 0, the death clip 0x6c, NPC_STATE_KNOCKDOWN */
#define NPC_CMD_GET_UP           0xd  /* clip 0x22 (34 GET_UP) once, NPC_STATE_ONE_SHOT */
#define NPC_CMD_KEEP_DISTANCE    0xe  /* remember the declared actor to keep step_radius from */
#define NPC_CMD_ITEM_UNHIDE      0xf  /* clears the held item's hidden flag */
#define NPC_CMD_WEAPON_DRAW      0x10 /* arm_state 2, NPC_STATE_ARM_WEAPON */
#define NPC_CMD_IDLE             0x11 /* IDLE looped, NPC_STATE_IDLE */
#define NPC_CMD_UNFURL           0x13 /* clip 0xde (222) blended and looped, NPC_STATE_HOLD_POSE */
#define NPC_CMD_SHOUT            0x14 /* message 5 to every actor within 2.5 */
#define NPC_CMD_LAY_DOWN         0x1a /* clip 0x13 (19) looped, NPC_STATE_HOLD_POSE */
#define NPC_CMD_POSE_105         0x1f /* clip 0x69 (105) held on its last frame, NPC_STATE_NONE */
#define NPC_CMD_POSE_224         0x20 /* clip 0xe0 (224) looped, NPC_STATE_HOLD_POSE */
#define NPC_CMD_POSE_226         0x21 /* clip 0xe2 (226) once, NPC_STATE_ONE_SHOT */
#define NPC_CMD_POSE_182         0x22 /* clip 0xb6 (182) held on its last frame, NPC_STATE_NONE */
#define NPC_CMD_SIT              0x24 /* clip 0x25 (37 IDLE_SIT) looped, NPC_STATE_HOLD_POSE */
#define NPC_CMD_WEAPON_PUT_AWAY  0x26 /* arm_state 1, NPC_STATE_ARM_WEAPON */
#define NPC_CMD_POSE_104         0x27 /* clip 0x68 (104) held on its last frame, NPC_STATE_NONE */
#define NPC_CMD_POSE_106         0x28 /* clip 0x6a (106) held on its last frame, NPC_STATE_NONE */
#define NPC_CMD_POSE_224_BLEND   0x2f /* clip 0xe0 (224) crossfaded and looped, one-shot back to NPC_STATE_IDLE */
#define NPC_CMD_POSE_226_BLEND   0x30 /* clip 0xe2 (226) crossfaded and once, one-shot */

/* The stat block at Npc +0x268 (npc_init_stats fills it; its other fields
 * are named there). Only the fields these functions read. */
typedef struct NpcStats {
    unsigned short start_health; /* +0x00 npc_init_stats copies the spawn's value here; NPC_STATE_DOWNED restores it (verified) */
    unsigned short armor;        /* +0x02 damage taken off each hit, from the spawn's +0x184 (verified: npc_init_stats;
                                  * ActorArmor.armor, actor_take_damage) */
    float walk_speed;            /* +0x04 actor_step_walk_clip's speed (verified use) */
    float run_speed;             /* +0x08 actor_step_run_clip's speed (verified use) */
    float back_speed;            /* +0x0c the backstep speed (verified use: actor_back_away_step, as
                                  * ActorArmor.back_speed) */
    float turn_rate;             /* +0x10 the turn functions' rate (verified use) */
    unsigned int near_range;     /* +0x14 npc_target_in_range's reach, as a float (inferred) */
    int alarm_radius;            /* +0x18 copied from the type record's +0x18; creature_alert uses that word of the
                                  * same record as its alert radius (inferred) */
    unsigned int far_range;      /* +0x1c scaled by the target's answer to message 0x39 (inferred) */
    float view_angle;            /* +0x20 the view cone in degrees, from the spawn's +0x188 (verified use:
                                  * player_aim_input; ActorArmor.view_angle) */
} NpcStats;

/* A shot's row (npc_state_shoot): the clip to play, then the two frames that fire (low byte, next byte). */
typedef struct NpcShootRow {
    int clip;                    /* +0x00 (verified) */
    unsigned int frames;         /* +0x04 byte 0 and byte 1: the frames a shot is fired on (verified) */
} NpcShootRow;

typedef struct Npc {
    Actor actor;
    char actor_size_check[0x168 - sizeof(Actor)];   /* size guard: a negative size here means Actor grew past +0x168 */
    int model;                   /* +0x168 the model group npc_init gives actor_change_model (verified) */
    int world_section;           /* +0x16c the world section it is in (verified: actor_create, actor_integrate) */
    unsigned int draw_flags;     /* +0x170 KIND_DATA_ bits (verified: actor_draw, actor_draw_pass) */
    int kind;                    /* +0x174 20 (0x14): a flag of the first update sets (verified use; meaning open) */
    Actor *spawner;              /* +0x178 the spawn that made it, 0 none (verified: spawn_copy) */
    int spawn_health;            /* +0x17c hit points at spawn, copied to the actor's (verified: npc_init_stats,
                                  * npc_serialize) */
    int max_health;              /* +0x180 full health: the stat block's start_health takes its low half; message 0x86
                                  * changes it (verified: npc_init_stats, npc_message) */
    int armor_value;             /* +0x184 damage taken off each hit: its low half goes to the stat block's +0x02;
                                  * message 0x86 changes it (verified: npc_init_stats, npc_message) */
    float view_angle;            /* +0x188 the view cone in degrees, copied to the stat block's view_angle (verified:
                                  * creature_look_around) */
    int route_goal;              /* +0x18c path node index it routes to; -1 none (verified: npc_idle) */
    int pending_item;            /* +0x190 declared item index to take; -1 none (verified: npc_update) */
    int near_range;              /* +0x194 the near range, copied to the stat block; message 0x46 changes it (verified:
                                  * npc_init_stats, npc_message) */
    int far_range;               /* +0x198 the sight range, copied to the stat block; message 0x46 changes it
                                  * (verified: npc_init_stats, npc_message) */
    unsigned int hit_colour;     /* +0x19c packed 0x00RRGGBB: npc_message's hit sparks (verified use; role inferred) */
    int shadow;                  /* +0x1a0 shadow mode: 1 or 3 casts one; PAT_SetShadow writes it (verified:
                                  * shadow_register, script_run_actions) */
    float body_mass;             /* +0x1a4 the body's mass, answered to message 0x74 (verified: actor_create_body,
                                  * body_resolve_contact) */
    char unknown_1a8[0x0c];      /* +0x1a8..+0x1b3 nothing reads them for a character (verified: no use in npc_*.c;
                                  * creature.h has effect words here) */
    void *script;                /* +0x1b4 script action list; 0 none (verified) */
    int script_count;            /* +0x1b8 (verified: script_run_actions arg) */
    int script_cursor;           /* +0x1bc (verified: passed by address) */
    int script_mask;             /* +0x1c0 (verified) */
    struct NpcShootRow *shoot_row; /* +0x1c4 the current shot's row: clip and the frames it fires on; 0 none (verified use: npc_state_shoot) */
    float fade_in;               /* +0x1c8 0..1: how faded in it is; npc_init sets 1.0 (verified: actor_tick_timers,
                                  * ActorFadeData.fade_in) */
    float cooldown;              /* +0x1cc falls 1/600 a tick to 0 (verified: actor_tick_timers,
                                  * ActorFadeData.cooldown) */
    float step_radius;           /* +0x1d0 the radius or distance the move states pass (verified use) */
    int held_type;               /* +0x1d4 the held item's type (+0x24), set by npc_hold_item (verified) */
    int watched;                 /* +0x1d8 the actor it watches (an Actor pointer), 0 none; no idle variant is rolled
                                  * while set (verified: npc_message, npc_change_state, npc_idle) */
    Actor *weapon;               /* +0x1dc held gun actor; 0 none (verified use) */
    Actor *forward_to;           /* +0x1e0 message 0x33 is passed on to it; set by message 0x32 (verified use) */
    Actor *notify;               /* +0x1e4 actor told (message 1) when a scripted clip ends (inferred) */
    float timer;                 /* +0x1e8 seconds (counts down by FRAME_TIME; negative counts up by 1) (verified) */
    int wait_trigger;            /* +0x1ec trigger that ends the wait step; 0 none (verified) */
    int wait_arg;                /* +0x1f0 set by messages 0x38 and 0x3c; its bit 2 stops message 0x89 (verified use; meaning open) */
    int path_walk;               /* +0x1f4 nonzero: it walks its route, 0: it runs; set by message 0x3a (verified:
                                  * path_follow_step) */
    int last_damage_type;        /* +0x1f8 the type (second word) of the last hit, message 10; message 0x83 compares it (verified) */
    Actor *best_light;           /* +0x1fc the nearest light, which its shadow follows (verified: actor_select_lights) */
    Actor *second_light;         /* +0x200 the next one (verified: actor_select_lights) */
    char unknown_204[0x04];      /* +0x204 nothing reads it for a character */
    int update_trigger;          /* +0x208 trigger that must be set for it to update (verified: trigger_get) */
    int voice_line_0;            /* +0x20c first of three voice-over lines it says when used; set by message 0x50
                                  * (AssignVO) (verified: npc_message) */
    int voice_line_1;            /* +0x210 second voice-over line (verified: npc_message) */
    int voice_line_2;            /* +0x214 third voice-over line (verified: npc_message) */
    int recovers;                /* +0x218 nonzero: knocked down it lies, then gets up again; killed by the player it
                                  * ends the game (verified: npc_update, npc_message) */
    int arm_state;               /* +0x21c nonzero stops it looking for targets; 2 -> 3 around the gun's raise (inferred) */
    int leader;                  /* +0x220 the actor it follows when idle, 0 none (an Actor pointer) (verified:
                                  * npc_update) */
    char unknown_224[0x04];      /* +0x224 nothing reads it for a character (verified: no use) */
    int voice;                   /* +0x228 sound / voice handle; -1 none (verified use) */
    int choice_args;             /* +0x22c message 0x44's data: the script action waiting for a button choice
                                  * (PAT_TestSplineController), 0 to end it (verified: script_run_actions, npc_message) */
    float stuck_timer;           /* +0x230 seconds stuck against a wall (flags2 0x100000) while engaging; counts down by FRAME_TIME otherwise (verified use: npc_engage_armed) */
    char unknown_234[0x34];      /* +0x234..+0x267 nothing reads them for a character (verified: no use by name or
                                  * offset; creature.h has AI words here) */
    NpcStats *stats;             /* +0x268 (verified: npc_init_stats) */
    short health;                /* +0x26c (verified) */
    short pad_26e;               /* +0x26e alignment after health (verified: no use) */
    int state;                   /* +0x270 the NPC_STATE_* value above (verified: npc_update) */
    int state_return;            /* +0x274 the state a one-shot or wait goes back to (verified) */
    Actor *attached_child;       /* +0x278 the actor attach_to_joint hung on it; actor_detach_from_parent clears it
                                  * (verified) */
    Actor *target;               /* +0x27c (verified) */
    RwV3d move_target;           /* +0x280 point a move state walks to (verified) */
    char pad_28c[0x04];          /* +0x28c the vector's unused fourth word */
    int route_node;              /* +0x290 the path node it is running to (path.h ACTOR_ROUTE_NODE); npc_engage_armed
                                  * clears it when it has line of sight (verified) */
    int patrol_target;           /* +0x294 index of the node a patrol moves to (verified: path_node_run_actions) */
} Npc;

/* The line being spoken (0x2b7978): its handle, and who speaks it. */
typedef struct TalkLine {
    int levels;                  /* +0x00 the lip levels pointer (LipSync.levels), 0 when no line is being lip-synced
                                  * (verified: voice_lip_data) */
    unsigned int step;           /* +0x04 the next lip step (verified: LipSync.step) */
    unsigned int length;         /* +0x08 the step count (verified: LipSync.length) */
    int sound_handle;            /* +0x0c the voice line's sound handle (verified: LipSync.handle) */
    Actor *speaker;              /* +0x10 (verified) */
    int active;                  /* +0x14 nonzero while the speaker plays it (verified use) */
    float jaw_scale;             /* +0x18 scales the jaw's angle; npc_message stores a talk message's value or 1.0
                                  * (verified) */
    char unknown_1c[0x04];       /* +0x1c nothing reads it; LipSync ends at +0x1c (verified: no use) */
} TalkLine;
extern TalkLine talk_line AT(0x2b7978);
extern int npc_alert_flag AT(0x4111d0);   /* message 0x18 stores its first data word here (verified store; meaning open) */
extern int npc_dying_step AT(0x40f708);   /* 0 then 1 then game_over_set (verified use in NPC_STATE_DEAD; meaning open) */

/* The character type records: (type, record) pairs ended by a zero type
 * (verified: npc_type_stats). */
typedef struct NpcTypeEntry { int type; char *record; } NpcTypeEntry;
extern NpcTypeEntry npc_type_table[] AT(0x2b78b8);
extern char npc_default_type_record[] AT(0x412940);   /* what npc_type_stats returns for an unknown type */
extern NpcClipRow npc_armed_clip_table[] AT(0x2b8238);   /* the armed characters' clips, in the layout of npc_clip_table (inferred) */

/* What a state command (npc_change_state's second argument) holds; the
 * rest of it is open. */
typedef struct NpcCommand {
    char unknown_00[0x0c];       /* +0x00..+0x0b nothing in npc_change_state reads them (verified: no use) */
    int state;                   /* +0x0c the NPC_CMD_* command wanted (verified) */
    char weapon_type[0x04];      /* +0x10 a word: the weapon type to draw, 0 puts it away (inferred from the
                                  * player's command word at the same offset, which player_change_state reads,
                                  * verified there; message 0x87 writes 0 and no character function reads it) */
    int actor_index;             /* +0x14 declared actor index for NPC_CMD_KEEP_DISTANCE; -1 none (verified) */
    float radius;                /* +0x18 NPC_CMD_KEEP_DISTANCE: the distance to keep; must be above 0 (verified) */
} NpcCommand;

/* Per-model hold frames (0x365140, 0xc0 bytes each, indexed by the
 * animation record's model group): the first 0x40 bytes are a matrix whose
 * rows are the held item's axes and position in the hand joint (verified:
 * npc_hold_item). */
typedef struct HeldFrame {
    RwMatrix matrix;             /* +0x00 (verified use) */
    char unknown_40[0x80];       /* +0x40..+0xbf the rest of the 0xc0-byte stride: the next ModelRecord's first bytes
                                  * (verified: the table is model_records seen at +0x80) */
} HeldFrame;
extern HeldFrame held_frames[] AT(0x365140);

/* The same table seen from its record start (0xc0 bytes each from 0x3650c0, indexed by the actor's model group at +0xd4): the hold matrix
 * is at +0x80 (held_frames[model] = this + 0x80), and a word at +0x54 says whether a joint's world matrix is used as is
 * (verified: actor_spawn_gib_burst; the rest open). */
typedef struct ModelHoldRecord {
    char unknown_00[0x54];       /* +0x00..+0x53 ModelRecord's name, box and clump words (anim.h); not read through
                                  * this view (verified) */
    int joint_is_world;          /* +0x54 nonzero: a joint of this model gives its world matrix (RwFrameGetLTM) as is, else its local position goes through the hold matrix (verified use; role inferred) */
    char unknown_58[0x28];       /* +0x58..+0x7f ModelRecord's words up to its matrix (anim.h); not read through this
                                  * view (verified) */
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
int actor_play_and_turn(Actor *actor, float rate, int clip);       /* 0x198d20 */
void actor_play_and_back_step(Actor *actor, float speed, int clip); /* 0x198b08 */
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
void npc_state_shoot(Actor *actor);                                /* 0x1343c8 */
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
