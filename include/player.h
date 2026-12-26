/* player.h: the player actor (Nick) and the functions of his weapons,
 * movement and upper-body machine. Offsets are from the disassembly
 * (verified) unless marked; the states and clips are the port's
 * docs/research/player-rules.md. */
#ifndef PLAYER_H
#define PLAYER_H
#include "rlh.h"
#include "actor.h"
#include "weapon.h"
#include "gameplay.h"
#include "camera_actor.h"
#include "cone.h"
#include "camera.h"
#include "maths.h"
#include "anim_frames.h"

/* The player: an Actor, then his data block from +0x168. */
typedef struct Player {
    Actor actor;
    char actor_size_check[0x168 - sizeof(Actor)];   /* size guard: a negative size here means Actor grew past +0x168 */
    int template_model;          /* +0x168 the model group, given to actor_change_model by player_init (verified; the name is creature.h's) */
    int world_section;           /* +0x16c the world section he is in (verified: actor_integrate) */
    unsigned int draw_flags;     /* +0x170 KIND_DATA_ bits (verified: actor_draw) */
    char unknown_174[0x08];      /* +0x174 the type and spawner words of the common head; nothing reads them for the
                                  * player */
    int spawn_health;            /* +0x17c hit points at spawn, copied to health (verified: player_init) */
    unsigned int max_health;     /* +0x180 full health: the stat block's first short (verified: player_init,
                                  * player_message) */
    unsigned int armor_value;    /* +0x184 the stat block's armor at init and on message 0x86 (verified: player_init,
                                  * player_message) */
    float view_angle;            /* +0x188 the view cone in degrees, copied to the stat block's view_angle (verified:
                                  * creature_look_around) */
    int path_state;              /* +0x18c -1: the pending actions end in state 1, else state 0x29 (verified use: player_run_pending_actions; meaning open) */
    int pending_item;            /* +0x190 declaration index of an item to take on the next update, -1 none (verified:
                                  * player_state_machine) */
    unsigned int sight_near;     /* +0x194 message 0x46 stores it in the stat block's +0x14 (verified use; role inferred) */
    unsigned int sight_far;      /* +0x198 message 0x46: stat block +0x1c (verified use; role inferred) */
    unsigned int hit_colour;     /* +0x19c packed 0x00RRGGBB: player_on_hit scales it for the hit sparks' colour (verified use; role inferred) */
    int shadow;                  /* +0x1a0 shadow mode (verified: shadow_register, script_run_actions action 86) */
    float body_mass;             /* +0x1a4 his body's mass, answered to message 0x74 (verified: player_message,
                                  * actor_create_body, body_resolve_contact) */
    char unknown_1a8[0x0c];      /* +0x1a8..+0x1b3 nothing reads them for the player (verified: no use) */
    void *script;                /* +0x1b4 pending script action list, 0 none (verified: player_end_state) */
    int script_count;            /* +0x1b8 actions in the list (verified: script_run_actions argument) */
    int script_cursor;           /* +0x1bc the cursor script_run_actions advances (verified) */
    unsigned int script_flags;   /* +0x1c0 bit 0: run the path node's actions when the list ends (verified use) */
    char unknown_1c4[0x04];      /* +0x1c4 nothing reads it for the player (verified: no use; a character keeps its
                                  * shoot row here) */
    float fade_in;               /* +0x1c8 0..1 how faded in he is; hit type 9 lowers it, and at 0 or less flags2 bit 2
                                  * hides him (verified: actor_tick_timers, player_on_hit) */
    float cooldown;              /* +0x1cc falls 1/600 a tick to 0 (verified: actor_tick_timers) */
    float step_radius;           /* +0x1d0 the radius / speed the path-walk and path-run states pass (path_step_walk, path_step_run; verified use) */
    int weapon_type;             /* +0x1d4 the held weapon's type (verified) */
    Actor *watched;              /* +0x1d8 the actor he watches and aims at, 0 none (verified: player_message,
                                  * player_change_state) */
    Weapon *weapon;              /* +0x1dc the held weapon actor, 0 none (verified) */
    Actor *listener;             /* +0x1e0 the actor message 0x32 registers; message 0x33 is forwarded to it (verified) */
    Actor *item;                 /* +0x1e4 the item being picked up, used or put down by states 6, 7, 0x20-0x25 (verified use; role inferred) */
    float ladder_timer;          /* +0x1e8 counts down 1 per update while the ladder clip 0xd0 plays; gravity returns at 0 (verified use; unit open) */
    int wait_trigger;            /* +0x1ec trigger that ends the wait state 0x13; 0 none (verified: trigger_get) */
    unsigned int wait_flags;     /* +0x1f0 states 0x13 / 0x14: bit 1 stops message 0x89 from ending the wait (verified use; role inferred) */
    int path_walk;               /* +0x1f4 nonzero: he walks his route, 0: he runs; set by message 0x3a (verified:
                                  * player_state_machine, path_follow_step) */
    int last_hit_type;           /* +0x1f8 the type (second word) of the last hit, message 10 (verified: player_on_hit; as Npc.last_damage_type) */
    Actor *best_light;           /* +0x1fc the nearest light, which his shadow follows (verified: actor_select_lights) */
    Actor *second_light;         /* +0x200 the next one (verified) */
    int voice_over;              /* +0x204 the voice-over handle state 0x14 waits on (voice_over_is_playing; verified) */
    int armed;                   /* +0x208 nonzero: armed clips are used (player_clip_armed; inferred meaning) */
    int upper_request;           /* +0x20c upper-body draw (1) / holster (2) request; 3 after a holster (verified) */
    int choice_args;             /* +0x210 message 0x44's data: the script action waiting for a button choice
                                  * (PAT_TestSplineController); cleared when he dies (verified: player_message,
                                  * player_on_hit) */
    char unknown_214[0x10];      /* +0x214..+0x223 nothing reads them (verified: no use by name or offset) */
    int armor_charges;           /* +0x224 armour charges: each hit uses one while nonzero (verified: player_on_hit) */
    unsigned int armor_reduction;   /* +0x228 damage the worn armour takes off each hit: the stat block's armor while
                                     * charges last (verified: player_on_hit) */
    char unknown_22c[0x04];      /* +0x22c player_init clears it; nothing reads it (verified) */
    int armour_sound;            /* +0x230 played when a charge absorbs a hit (verified use: player_on_hit; role inferred) */
    char unknown_234[0x34];      /* +0x234..+0x267 nothing reads them for the player (verified: no use by name or
                                  * offset) */
    unsigned short *stats;       /* +0x268 stat block (NpcStats in npc.h; its first two shorts are written on load; verified) */
    short health;                /* +0x26c hit points; positive = alive (verified: actor_alive, player_fire; same field as Actor.health) */
    char pad_26e[0x02];          /* +0x26e alignment */
    int state;                   /* +0x270 a PLAYER_* state, the machine's case (player-rules.md; verified) */
    int state_return;            /* +0x274 the state to go back to (verified) */
    Actor *attached_child;       /* +0x278 the actor attach_to_joint hung on him (verified) */
    Actor *target;               /* +0x27c the aim target (verified: sent in message 0x57) */
    /* +0x280 the point the player's walk (state 0x31) and run (0x36) states head for; the four
     * bytes after the point are open (verified use: the word path.h's ACTOR_MOVE_TARGET names,
     * as Npc.move_target) */
    char move_target[0x10];
    void *path_node_prev;        /* +0x290 a path node: message 0x2b runs its actions (mask 8) when the node is out of reach (verified use; role inferred) */
    int path_node;               /* +0x294 index of the path node whose actions run when the pending list ends (verified use) */
} Player;

/* The upper-body machine's modes, AnimState.state (+0x64), run by player_upper_update
 * (the port's player-rules.md; verified). */
#define UPPER_HOLD     1
#define UPPER_RESTART  2
#define UPPER_AIM      3
#define UPPER_FIRE     0xb
#define UPPER_DRAW     0x16
#define UPPER_RELOAD_PENDING 0x18
#define UPPER_RELOAD   0x19

/* Player.state (+0x270): player_state_machine's case and what p->state_return goes
 * back to (the port's player-rules.md, verified from the switch and what each case
 * runs; the clip ids in the notes are the executable's own names, 0x3c3668). A
 * value nothing in the code sets or tests is left out. */
#define PLAYER_NONE           0     /* no state: the posed commands (0x1f-0x28) leave it here and the machine does nothing (verified) */
#define PLAYER_IDLE           1     /* idle: the idle variants or a talk clip; most states end here (verified) */
#define PLAYER_WEAPON_POSE    3     /* holds the weapon pose clip, player_pose_clip (verified) */
#define PLAYER_PICKUP_WEAPON  6     /* clip 0x62 (ANIM_PICKUP) once; its event frame takes the item, then back to idle (verified) */
#define PLAYER_DROP_ITEM      7     /* puts the held item down half a body ahead, shows it and lets go (verified) */
#define PLAYER_QUICK_TURN     0xa   /* clip 27 (ANIM_QUICK_TURN; 28 armed) turning in place, then back to idle (verified: player_quick_turn_clip) */
#define PLAYER_SCRIPTED       0xc   /* a script action list is pending: runs it, and may go on to PLAYER_SCRIPT_ACTIONS (verified) */
#define PLAYER_FINE_LEFT      0xd   /* the fine move's turn left: clip 18 (ANIM_IDLE_TURN_LEFT; 150 armed) (verified) */
#define PLAYER_FINE_RIGHT     0xe   /* its turn right: clip 17 (ANIM_IDLE_TURN_RIGHT; 151 armed) (verified) */
#define PLAYER_TURN_TO_ACTOR  0xf   /* turns to p->target, then back to idle (verified) */
#define PLAYER_ONESHOT_CLIP   0x10  /* a clip once: player_ladder_step ends it and goes back to p->state_return (verified) */
#define PLAYER_LADDER_STATE   PLAYER_ONESHOT_CLIP   /* the ladder code's name for it; the ladder climbs end in it too (verified) */
#define PLAYER_UPPER_ONCE     0x12  /* one upper-body clip once: ends with it, or at draw request 3 (verified) */
#define PLAYER_WAIT           0x13  /* waits on the clip, a trigger, seconds or updates (ladder_timer), then p->state_return (verified) */
#define PLAYER_VOICE_WAIT     0x14  /* waits for the voice-over to end, then p->state_return (verified) */
#define PLAYER_DEAD           0x15  /* dead: nothing but the aim flag is cleared (verified) */
#define PLAYER_HELD_POSE      0x1a  /* a held pose: waits for its clip, then runs the pending script list (verified) */
#define PLAYER_TYPING_WAIT    0x1b  /* PLAYER_CMD_TYPING: counts down on the typing clip's end marker, then plays PLAYER_TYPING_CLIP backwards once (verified use; role open) */
#define PLAYER_STUNNED        0x1c  /* stunned: clip 0x17 loops, then 0x19 gets him up, then back to idle (verified) */
#define PLAYER_USE_HIGH       0x20  /* the high operate clip, PLAYER_USE_HIGH_CLIP; message 1 to the item at its event frame (verified) */
#define PLAYER_USE_MEDIUM     0x21  /* message 0x36 with nonzero data: the medium operate clip (0x7c with a weapon held, else 0x7b); the item's message 1 carries 0 (verified) */
#define PLAYER_USE_MEDIUM_ALT 0x22  /* message 0x36 with data 0: the same clip; the item's message 1 carries 1, the inverse of the data (verified) */
#define PLAYER_USE_LOW        0x23  /* the low operate clip, PLAYER_USE_LOW_CLIP; message 1 to the item at its event frame (verified) */
#define PLAYER_PICKUP_ITEM    0x24  /* message 6 to the item, then into the inventory; back to idle (verified) */
#define PLAYER_MELEE          0x25  /* clips 0x8c / 0x8d (ANIM_KICK / ANIM_RIFLE_BUTT): hits the nearest creature at the event frame (verified) */
#define PLAYER_WALK_BACK      0x28  /* player_walk_back_clip backwards (verified) */
#define PLAYER_FOLLOW_PATH    0x29  /* path_follow_step at the speed message 0x3a saved (path_walk); ends into idle (verified) */
#define PLAYER_WALK           0x2a  /* player_walk_clip forward (verified) */
#define PLAYER_PATH_WALK      0x2b  /* path_follow_step at walking speed (verified) */
#define PLAYER_SIDE_STEP_LEFT 0x2d  /* the lock-on stick left: clip 201 (ANIM_WALK_SIDE_STEP_LEFT) at the negative run speed (verified use; side inferred from the port's test) */
#define PLAYER_SIDESTEP       0x2e  /* player_sidestep with sidestep_direction until the probe is blocked (verified) */
#define PLAYER_SIDE_STEP_RIGHT 0x2f /* the lock-on stick right: clip 200 (ANIM_WALK_SIDE_STEP_RIGHT) at the run speed (verified use; side inferred from the port's test) */
#define PLAYER_STICK_MOVE     0x30  /* move_blend of the walk and run clips at the stick's magnitude (verified) */
#define PLAYER_MOVE_WALK      0x31  /* path_step_walk to move_target, within step_radius (verified) */
#define PLAYER_RUN_FORWARD    0x34  /* player_run_clip at the run speed; the chase and the fine move set it (verified) */
#define PLAYER_PATH_RUN       0x35  /* path_follow_step at the run speed (verified) */
#define PLAYER_MOVE_RUN       0x36  /* path_step_run to move_target, within step_radius (verified) */
#define PLAYER_HIT_REACTION   0x38  /* clips 248-251, then +4 recover or +8 die once (verified) */
#define PLAYER_DODGE          0x39  /* a dodge roll: player_dodge_step moves a sixth of dodge_vector each update (verified) */
#define PLAYER_SCRIPT_ACTIONS 0x3a  /* script_run_actions on the pending list (verified) */

/* The clips the player's states and commands play, by the executable's own clip
 * name table (0x3c3668; the ids and names are verified there). */
#define PLAYER_PICKUP_CLIP    0x62   /* ANIM_PICKUP: PLAYER_PICKUP_WEAPON */
#define PLAYER_STUN_CLIP      0x17   /* ANIM_IDLE_KNOCK_DOWN: PLAYER_STUNNED's loop */
#define PLAYER_GETUP_CLIP     0x19   /* ANIM_GET_UP_FROM_KNOCK_DOWN: PLAYER_STUNNED's get-up */
#define PLAYER_USE_HIGH_CLIP  0x7a   /* ANIM_OPERATE_HIGH: PLAYER_USE_HIGH */
#define PLAYER_USE_MEDIUM_CLIP 0x7b  /* ANIM_OPERATE_MEDIUM: PLAYER_USE_MEDIUM and _MEDIUM_ALT without a weapon */
#define PLAYER_USE_MEDIUM_RIFLE_CLIP 0x7c   /* ANIM_OPERATE_MEDIUM_RIFLE: the same two with a weapon held */
#define PLAYER_USE_LOW_CLIP   0x7d   /* ANIM_OPERATE_LOW: PLAYER_USE_LOW */
#define PLAYER_KICK_CLIP      0x8c   /* ANIM_KICK: PLAYER_MELEE */
#define PLAYER_RIFLE_BUTT_CLIP 0x8d  /* ANIM_RIFLE_BUTT: PLAYER_MELEE, the one for a creature over 1.0 up */
#define PLAYER_LOOK_BACK_CLIP 0xc2   /* ANIM_NICK_LOOK_BACK: the pose PLAYER_WAIT and PLAYER_VOICE_WAIT hold */
#define PLAYER_LADDER_LEFT_CLIP 0xce   /* ANIM_LEFTSIDE_MOUNT_LADDER: the left-side ladder mount */
#define PLAYER_LADDER_RIGHT_CLIP 0xcf  /* ANIM_RIGHTSIDE_MOUNT_LADDER: the right-side ladder mount */
#define PLAYER_TYPING_CLIP    0xde   /* ANIM_TYPING: PLAYER_TYPING_WAIT's clip */
#define PLAYER_HIT_CLIP_FIRST 0xf8   /* ANIM_NICK_NEW_HIT_FRONT: the four hit clips are 0xf8-0xfb, recover +4, death +8 (verified use) */

/* The enable flags of each weapon type (types 0x11f..0x132): primary and
 * alternate allowed, then the id of its disabled message (player_serialize
 * saves only the first two; verified, the port's player_set_weapon_enabled). */
typedef struct WeaponEnableRow {
    int primary;                 /* +0x00 the type may be fired with the primary button (verified: player_try_fire) */
    int alternate;               /* +0x04 ...and with the alternate button (verified: player_try_fire) */
    int disabled_text_id;        /* +0x08 its "disabled" message's id in weapon_disabled_texts
                                  * (verified use: player_try_fire's string_lookup) */
} WeaponEnableRow;
extern WeaponEnableRow weapon_enabled[WEAPON_TYPE_COUNT] AT(0x2b8850);
extern float talk_scale AT(0x2b8958);           /* the record's +0x18: the line's jaw scale (verified) */
extern Actor *talk_owner AT(0x40f75c);          /* the actor now talking with the player; message 0x49 asks to talk, 0x4a ends (verified use; role inferred) */
extern Actor *talk_next AT(0x40f760);           /* the actor waiting to talk (verified use; role inferred) */
extern int talk_next_tick AT(0x40f7f0);         /* update_counter when the waiting actor first asked; dropped after 2 updates of silence (verified use) */
extern int player_last_heal AT(0x40feb4);       /* hit points the last health item gave (message 0x21; verified write, role inferred) */
extern int player_last_ammo AT(0x40feb8);       /* the ammo/second-meter amount last given (message 0x8e writes the old value, then the amount; verified) */
extern int player_switch_lock AT(0x40f7cc);   /* saved by player_serialize: "the switch lock" of the port's notes (open) */

/* Globals the player code reads (small ones: AT). */
extern int player_run_disabled AT(0x40f734);   /* set by message 0x67 DisableRunning: no stick movement (verified use; setter from the port's notes) */
extern int player_alt_fire AT(0x40f744);       /* alternate fire button held (the port's findings.md) */
extern int player_down_flag AT(0x40f750);      /* hit while stunned or dead: 1 picks a random down clip (open) */
extern int player_down_clips[2] AT(0x40f728);  /* clips for a hit while down, picked by rand_bell's sign (verified use; meaning open) */
extern int player_dodge_timer AT(0x4111f8);    /* dodge countdown (the port's function-notes: player_dodge_step) */
extern int player_hit_side_clips[4] AT(0x2b8538);   /* hit clips by side: 248-251 (the port's player-rules.md) */
extern int player_talk_clips[6] AT(0x2b8520);   /* Nick's talking clips (verified: player_pick_talk_clip) */
extern char player_grip_table[] AT(0x2b85d0);  /* per-type grip records player_weapon_grip_fallback reads (open) */

float player_stick_magnitude(void);                      /* 0x138d38 */
float player_move_speed(Player *p);                      /* 0x138da8 */
int player_clip_armed(Player *p, int clip, int armed_clip);   /* 0x138e50 */
int player_walk_clip(Player *p);                         /* 0x138e60 */
int player_walk_back_clip(Player *p);                    /* 0x138ec8 */
int player_run_clip(Player *p);                          /* 0x138ee8 */
int player_pose_clip(Player *p);                         /* 0x138f98 */
int player_start_weapon_draw_or_stow(Player *p, int state, int check_pistol);   /* 0x139018 */
void player_weapon_hold(Player *p);                      /* 0x1390c8 */
int player_posed_state_clip(int state);                  /* 0x139208 */
void player_end_state(Player *p, int state);             /* 0x139828 */
void player_upper_update(Player *p);                     /* 0x139848 */
int player_reload(Player *p);                            /* 0x138008 */
int player_reload_pending(Player *p);                    /* 0x138148 */
void player_weapon_attach(Player *p, Weapon *weapon);    /* 0x1384c0 */
int player_cycle_weapon(Player *p, int backwards, int type);   /* 0x138600 */
Weapon *player_add_inventory_item(Player *p, Weapon *item);    /* 0x138868 */
int player_hit_clip(Player *p, Actor *from, int *side, int *flag);   /* 0x138b48 */

/* Callees outside this batch. */
void player_start_clip_unless_playing(Player *p, int a1, int a2);   /* 0x137568 */
int player_pick_talk_clip(Player *p);                    /* 0x1379e8 */
int player_serialize(Player *p, int mode, char *buffer);   /* 0x137218 */
void player_start_aim_clip(Player *p);                   /* 0x137b28 */
int player_try_fire(Player *p, int alt_fire);            /* 0x137be8 */
void player_weapon_grip_fallback(Weapon *weapon, void *a1, void *a2);   /* 0x138218 */
int actor_upper_event(Actor *actor);                     /* 0x192190 */
int hit_side(RwV3d *pos, RwV3d *a, RwV3d *b, RwV3d *other_pos, int arg);   /* 0x1a3a38 */
void matrix_copy_rows(void *frame, float *out);          /* 0x1cfd90 */


/* ---- ladder, pending actions, aiming, scope, fire (0x139c40-0x13e2a8) ---- */

#define PLAYER_LADDER_CLIP  0xd0
#define ACTOR2_STEPPED 0x40000     /* actor flags2: set by player_dodge_step before it moves the player (open meaning) */

/* Weapon mode_flags bit 0x1000: the weapon shoots; clear: a scoped weapon (verified use in player_fire; names inferred). */
#define WEAPON_MODE_SHOOTS 0x1000

extern float dodge_vector[3] AT(0x2b8960);      /* one dodge's total move; a sixth is taken per update (verified use: player_dodge_step) */
extern float lockon_move_vector[3] AT(0x2b8970);   /* cleared by player_aim_input when the lock-on move is off (open) */
extern float scope_forward[3] AT(0x2b8990);     /* x and z used as the player's facing when the scope view ends (verified use; y ignored) */
extern int player_scope_pending_end AT(0x40f73c);   /* player_scope_camera_end restores the camera when set (open) */
extern int player_scope_view_flag AT(0x40f740); /* cleared by the scope end and by player_aim_input (open) */
extern int guided_projectile AT(0x40f784);      /* the guided projectile (an Actor *) the scope view follows; nonzero makes a scoped weapon enter the scope view, passed as the first int to player_scope_camera (inferred; was named player_scope_zoom) */
/* A type of its own, not an int (verified: player_aim_input's stores to the two are ordered apart from the int stores
 * beside them; the names are ours). */
typedef enum PlayerAimSwitch { PLAYER_AIM_OFF, PLAYER_AIM_ON } PlayerAimSwitch;
extern PlayerAimSwitch player_aim_flag_730 AT(0x40f730);    /* cleared by player_aim_input (open) */
extern PlayerAimSwitch player_aim_flag_774 AT(0x40f774);    /* cleared by player_aim_input (open) */
extern int player_fire_held AT(0x40f71c);       /* set while a fire button is down, cleared otherwise (open) */
extern int player_fire_held2 AT(0x40f720);      /* cleared with it when no fire button is down (open) */
#include "fine_move.h"
extern float lock_grace AT(0x40f7bc);           /* seconds a lost lock target is kept, up to 0.5 (verified use) */
extern Actor *lock_last_target AT(0x40f7c0);    /* the last locked target (verified use) */
extern float lock_clear_clock AT(0x40f7c4);     /* time (seconds) of the previous press of button 0x800 (verified use) */
extern int scope_camera_restored AT(0x40f804);  /* set to 1 whenever the scope view puts the camera back (open) */
extern float default_view_window AT(0x411204);  /* the window camera_set_view_window gets back (open) */
extern RwV3d scope_saved_eye AT(0x412c60);      /* the camera position saved when the scope view began (inferred) */
extern float scope_saved_view[4][4] AT(0x412cb0);   /* the view matrix saved then (inferred) */

void actor_place_oriented(Actor *actor, RwV3d *pos, RwV3d *forward, RwV3d *up);   /* 0x18d1a8 */
void light_clear_shot_flag(void);                       /* 0x152170 */
void actor_enable_gravity(Actor *actor);                /* 0x18d100 */
void player_equip_weapon(Player *p, Weapon *weapon);    /* 0x138ab8 */
void actor_set_body_position(Actor *actor, RwV3d *to);  /* 0x194b10 */
int player_scope_camera(float fov, int zoom, int a1);   /* 0x13bea0 */
int player_fire_shot(Player *p, int a1, RwV3d *segment, float range);   /* 0x13c6b0: segment is {from, to} */
int player_lockon_move(Player *p, int flags);          /* 0x13b368 */
int actor_turn(Player *p, int flags);                   /* 0x13d570 */
void actor_rotate_y(Actor *actor, int steps);           /* 0x110040 */
void player_fine_move(Player *p, int flags);            /* 0x13d320 */
Actor *player_find_lock_target(Player *p, Actor *prefer, float range, int mode, int flag);   /* 0x13b060 */
int player_fire_button_state(Player *p);                /* 0x13b040 */
void player_scope_camera_end(void);                     /* 0x13cf80 */
float heading_step_down(float from, float to, float rate);   /* 0x13d408 */
float heading_step_up(float from, float to, float rate);     /* 0x13d4b0 */
float fmodf(float x, float y);
float atan2f(float y, float x);   /* libm 0x282820 */
extern int player_dodge_direction AT(0x40f7f4);   /* which way the dodge rolls: 1 right, 2 left, 3 forward, 4 back (written by player_lockon_move with clips 0xe6 / 0xe7 / 0xe9 / 0xe8; verified writes, readers open) */

/* Nick's idle variants (player_choose_idle_clip): 0x18-byte records in three
 * tables (verified from the disassembly; the port's findings.md has the values). */
typedef struct PlayerIdleVariant {
    int clip;                    /* +0x00 the variant's clip (verified) */
    float chance;                /* +0x04 a rand() / 2^31 under it starts the clip (verified) */
    float gap;                   /* +0x08 seconds since last_start before it may start again (verified) */
    float last_start;            /* +0x0c seconds (update_counter / 30) it last started; written (verified) */
    int from_a;                  /* +0x10 it may start when the clip to return to is this one... (verified) */
    int from_b;                  /* +0x14 ...or this one (verified) */
} PlayerIdleVariant;
extern PlayerIdleVariant player_idle_unarmed[1] AT(0x2b8548);   /* nothing held */
extern PlayerIdleVariant player_idle_armed[3] AT(0x2b8560);     /* a weapon held, not drawn (+0x208 clear) */
extern PlayerIdleVariant player_idle_aiming[1] AT(0x2b85a8);    /* +0x208 set */
extern int player_idle_frozen AT(0x410598);   /* set by the script action ToggleRandomIdle: only the table's first clip is looped (verified) */
void player_choose_idle_clip(Player *p);   /* 0x1375b8 */

/* ---- player_state_machine 0x139e10 ---- */
extern float player_cooldown AT(0x40f754);      /* Nick's reaction cooldown, seconds: loses 1/30 an update while at or above 0 (verified: player_state_machine; the port's findings.md) */
extern float player_timer_764 AT(0x40f764);     /* a countdown in seconds that loses 1/30 an update while nonzero (verified use; role open) */
extern float player_stun_timer AT(0x40f74c);    /* state 0x1c (stunned): seconds left before the get-up clip 0x19 (verified use; set elsewhere) */
extern int talk_active AT_ABS(0x2b8940);            /* the talk record's active word: idle state talks while it and talk_voice are set (verified use; the port's player-rules.md) */
extern int talk_voice AT(0x2b8954);             /* the talk record's word +0x14, the voice line's argument 3 (verified use) */
extern int breath_on AT_ABS(0x2b85c0);              /* player_set_breathing's switch: while set a breath effect plays at joint 3000 (verified: the port's player-rules.md) */
extern int breath_interval AT(0x2b85c4);        /* updates between breaths (verified) */
extern int breath_jitter AT(0x2b85c8);          /* random spread of the interval, updates (verified) */
extern int breath_next AT(0x2b85cc);            /* the update_counter value of the next breath (verified) */
extern int sidestep_direction AT(0x411200);     /* player_sidestep's direction (state 0x2e); nothing sets it (the port's gaps.md) */

void player_ladder_step(Player *p);                      /* 0x139c40 */
void player_run_pending_actions(Player *p);              /* 0x139d48 */
void player_state_machine(Player *p);                    /* 0x139e10 */
int player_quick_turn_clip(Player *p);                   /* 0x138f78 */
int player_turn_0d_clip(Player *p);                      /* 0x138f38 */
int player_turn_0e_clip(Player *p);                      /* 0x138f58 */
void actor_detach_stub(Actor *item);                     /* 0x192cb0 */
void player_sidestep(Player *p, int direction, float speed);   /* 0x198968 */
int collision_player_probe(Player *p, float distance);   /* 0x1a2bc0 */

extern int player_fire_cycle_done AT(0x40f76c);   /* player_try_fire: the fire clip's cycle is over (set from actor_upper_done; verified use, role inferred) */
extern int player_fire_started AT(0x40f770);      /* player_try_fire: the shot's message 1 has been sent and message 0x61 is due at the clip's end frame (verified use, role inferred) */
extern char *weapon_disabled_texts[] AT(0x3bdc00);   /* the table string_lookup reads the "this weapon is disabled" texts from (verified use: player_try_fire) */

/* A state command (player_change_state's second argument), as npc.h's
 * NpcCommand; only the words read. The command's number in .state is the script's
 * state argument (arg1 of PAT_ChangeActorState, message 0x47), not a Player.state:
 * each case picks a clip and the state to go to (the port's prologue-rules.md A2;
 * verified from the jump table and the cases). */
typedef struct PlayerCommand {
    char unknown_00[0x0c];       /* +0x00..+0x0b nothing in player_change_state reads them (verified: no use) */
    int state;                   /* +0x0c the state wanted (verified) */
    int weapon_type;             /* +0x10 PLAYER_CMD_SET_WEAPON and PLAYER_CMD_WEAPON_DRAW: the weapon type; 0 puts it away (verified) */
    int actor_index;             /* +0x14 PLAYER_CMD_FOLLOW_ACTOR: the declared actor index; -1 none (verified) */
    float radius;                /* +0x18 PLAYER_CMD_FOLLOW_ACTOR: the distance to keep; must be above 0 (verified) */
    unsigned int count;          /* +0x1c PLAYER_CMD_TYPING, _LADDER_UP and _LADDER_DOWN: the wait / pull count, as a float in Player.ladder_timer (verified) */
} PlayerCommand;

/* The state commands whose role is clear (prologue-rules.md A2; verified unless
 * the note says otherwise; the clip notes are the executable's own clip names).
 * 0x04 and 0x14 have no name here: their role is open. */
#define PLAYER_CMD_WEAPON_POSE       0x01   /* the weapon pose clip (player_pose_clip) looped, PLAYER_WEAPON_POSE, armed (verified) */
#define PLAYER_CMD_LADDER_DOWN       0x03   /* clip 0xd0 (ANIM_UP_LADDER) once backwards, count pulls: the level-end descent (verified: the port's measured use) */
#define PLAYER_CMD_LADDER_LEFT_MOUNT 0x05   /* clip 0xce (ANIM_LEFTSIDE_MOUNT_LADDER) once; the port's measured climb plays it as the step off the top (verified use; left side from the clip name) */
#define PLAYER_CMD_LADDER_RIGHT_MOUNT 0x06  /* clip 0xcf (ANIM_RIGHTSIDE_MOUNT_LADDER) once (verified use; role from the clip name) */
#define PLAYER_CMD_LADDER_MOUNT      0x07   /* clip 0xd0 from its start to its loop start: the climb's still first second (verified: the port's measured climb) */
#define PLAYER_CMD_LADDER_LEFT_UNMOUNT 0x08 /* clip 0xce once backwards (inferred: the left mount reversed) */
#define PLAYER_CMD_LADDER_RIGHT_UNMOUNT 0x09 /* clip 0xcf once backwards (inferred: the right mount reversed) */
#define PLAYER_CMD_LADDER_UP         0x0a   /* clip 0xd0 once from a stored time, count pulls: the climb (verified: the port's measured climb) */
#define PLAYER_CMD_DIE               0x0b   /* hit points 0, PLAYER_HIT_CLIP_FIRST, PLAYER_HIT_REACTION, then PLAYER_DEAD (verified) */
#define PLAYER_CMD_GET_UP            0x0d   /* clip 34 (ANIM_GET_UP) once, one-shot (verified) */
#define PLAYER_CMD_FOLLOW_ACTOR      0x0e   /* keep the radius from the declared actor (watched, step_radius); -1 or a radius of 0 clears (verified) */
#define PLAYER_CMD_SET_WEAPON        0x0f   /* weapon_type 0 puts the held weapon away; else that type's weapon goes into his hand at once, no draw clip (verified) */
#define PLAYER_CMD_HOLSTER           0x10   /* player_start_weapon_draw_or_stow with PLAYER_UPPER_ONCE: holsters on its clip (verified) */
#define PLAYER_CMD_IDLE_HOLD         0x11   /* clears the armed flag, upper body hold, state idle (verified use; role from the port's notes) */
#define PLAYER_CMD_IDLE_RESTART      0x12   /* clears the armed flag, upper body restart, state idle (verified use; role from the port's notes) */
#define PLAYER_CMD_TYPING            0x13   /* PLAYER_TYPING_CLIP and PLAYER_TYPING_WAIT, count from .count (verified) */
#define PLAYER_CMD_LAY_DOWN          0x1a   /* clip 19 (ANIM_IDLE_LAY_DOWN) looped, PLAYER_HELD_POSE (verified) */
#define PLAYER_CMD_LOOK_BACK         0x1b   /* clip 0xc2 (ANIM_NICK_LOOK_BACK) once, one-shot (verified: the clip name) */
#define PLAYER_CMD_LOOK_BACK_REVERSE 0x1c   /* the same clip once backwards, one-shot (verified: the clip name and mode 6) */
#define PLAYER_CMD_POSE_OPEN_WHEEL   0x1f   /* posed on the last frame of clip 0x69 (ANIM_OPEN_WHEEL) (verified: player_posed_state_clip and the clip name) */
#define PLAYER_CMD_POSE_PUSH         0x22   /* posed on the last frame of clip 0xb6 (ANIM_PUSH) (verified: player_posed_state_clip and the clip name) */
#define PLAYER_CMD_TRANS_TO_WALL     0x25   /* clip 0xb1 (ANIM_TRANS_TO_WALL) once, held pose (verified) */
#define PLAYER_CMD_WEAPON_DRAW       0x26   /* draws the weapon type, upper request 1, PLAYER_UPPER_ONCE (verified) */
#define PLAYER_CMD_POSE_OPEN         0x27   /* posed on the last frame of clip 0x68 (ANIM_OPEN) (verified: player_posed_state_clip and the clip name) */
#define PLAYER_CMD_POSE_OPEN_CABINET 0x28   /* posed on the last frame of clip 0x6a (ANIM_OPEN_CABINET) (verified: player_posed_state_clip and the clip name) */
#define PLAYER_CMD_DUCK_TO_WALL      0x29   /* clip 0xee (ANIM_DUCK_TO_WALL) looped, held pose (verified) */
#define PLAYER_CMD_NICK_TYPING       0x2a   /* clip 0xef (ANIM_NICK_TYPING) looped, held pose (verified) */
#define PLAYER_CMD_HAND_ON_JESSIE    0x2b   /* clip 0xf0 (ANIM_NICK_HAND_ON_JESSIE) once, held pose (verified) */
#define PLAYER_CMD_FALL_BRIDGE_DEATH 0x2c   /* clip 0xf2 (ANIM_NICK_FALL_BRIDGE_DEATH) looped and blended, held pose (verified) */
#define PLAYER_CMD_FIX_BRIDGE        0x2d   /* clip 0xf1 (ANIM_NICK_FIX_BRIDGE) once, one-shot (verified) */
void player_change_state(Player *p, PlayerCommand *command);   /* 0x139250 */

/* ---- actor_turn 0x13d570 ---- */
extern float player_turn_heading AT(0x40f808);   /* actor_turn: -666 while it works out the heading, then 360 minus the actor's current heading in degrees (verified writes; role inferred) */
void stick_set(int port, float x, float y);      /* 0x1ace90: stores a raw stick pair for a port and its dead-zone-normalised values (the port's notes, inferred) */

/* ---- player_aim_and_fire 0x13e650 ---- */
extern int player_fire_flags AT(0x40f748);      /* player_aim_and_fire: the input flags & 0x20040 while a weapon is out and armed, else 0 (verified writes; readers open) */
extern int player_arm_toggle AT(0x40f7c8);      /* nonzero: input bit 1 toggles the armed flag (+0x208); zero: pad button 8 held keeps it armed (verified use; role inferred) */
Actor *inventory_pick_health(void);             /* 0x1b42b0: the health item to use, 0 none (name from the export; role inferred) */
void player_dodge_step(Player *p);              /* 0x13b228 */
int player_fire(Player *p, int flags);          /* 0x13d158 */
void player_aim_input(Player *p, int flags);    /* 0x13e2a8 */

/* ---- player_on_hit 0x13ecc8 ---- */
extern float armour_flash_a AT(0x40f7dc);       /* player_on_hit: the armour flash's first parameter, also half the knock-back of a charge (verified use; role inferred) */
extern float armour_flash_b AT(0x40f7d8);       /* its second (verified use; role open) */
extern float armour_flash_c AT(0x40f7e0);       /* its third (verified use; role open) */
extern float hit_rumble_scale AT(0x40f7e8);     /* the damage taken x this, plus a random spread, is the hit's rumble strength (verified use; role inferred) */
extern float hit_rumble_seconds AT(0x40f7ec);   /* the rumble's length (verified use; role inferred) */
void player_on_hit(Player *p, Actor *attacker, int *hit, int *side);   /* 0x13ecc8: message 10: hit = {damage, type, joint}; side = {0..3} to force a hit clip */
void player_aim_and_fire(Player *p, int flags);   /* 0x13e650: void in its definition (verified); nobody uses a result */

/* One row of player_grip_table (0x20 bytes, one per weapon type 0x11f-0x131; verified from weapon_grip_table_init and player_weapon_grip_fallback's use). */
typedef struct GripRow {
    RwV3d angles;                /* +0x00 degrees x, y, z (verified: weapon_grip_table_init's constants; role inferred) */
    float pad_0c;                /* +0x0c the angles vector's unused fourth word; the constructor never writes it
                                  * (inferred) */
    RwV3d offset;                /* +0x10 the offset in the hand's frame (inferred) */
    float pad_1c;                /* +0x1c the offset vector's unused fourth word (inferred) */
} GripRow;
void weapon_grip_table_init(void);                /* 0x140850: static constructor of player_grip_table */

extern RwV3d scope_start_velocity AT(0x412c50);   /* zeroed once, then copied to the player's velocity (+0xf0) when the scope view starts (verified use: player_fire_shot; role inferred) */
extern RwMatrix scope_base_view AT(0x412c70);    /* the scope view's starting orientation, from the player's (or his target's) facing; the view turns from it by the yaw and pitch (verified use: player_fire_shot) */
RwV3d *camera_right_vector(RwV3d *out, Camera *camera);   /* 0x1a0648 */
void light_set_shot_flag(void);                          /* 0x152160 */

/* The four breath globals (breath_on to breath_next, header: player.h) are consecutive words at 0x2b85c0 and the original
 * reaches all four off one base register (one address built, then 4(s0), 8(s0), 12(s0)): they are one record in its
 * source (inferred from the words). The file's cast of &breath_on to that record gives the same code; the header keeps
 * the four names. */
typedef struct BreathState {
    int on;       /* breath_on */
    int interval; /* breath_interval */
    int jitter;   /* breath_jitter */
    int next;     /* breath_next */
} BreathState;

#endif

void player_init_tuning_tables(void);                    /* 0x136700 */
void player_init(Player *p);                             /* 0x1370d8 */
void player_delete(Player *p);                           /* 0x137200 */
void player_free(void);                                  /* 0x137208 */
void player_orient_to_direction(Actor *actor, RwV3d *direction, RwV3d *up);   /* 0x13bd40: the third argument is passed by player_scope_camera and never read (verified) */
extern RwV3d missile_start_velocity AT(0x412c40);   /* zeroed once, then copied to the guiding player's velocity (+0xf0) when the missile view starts (verified use: player_scope_camera; role inferred) */
