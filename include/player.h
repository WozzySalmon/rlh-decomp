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
    char unknown_pad[0x168 - sizeof(Actor)];   /* a negative size here means Actor grew past +0x168 */
    char unknown_168[0x14];
    int saved_17c;               /* +0x17c saved by player_serialize (open) */
    unsigned int saved_180;      /* +0x180 saved; its low half goes to the stat block's first short on load (verified; meaning open) */
    unsigned int saved_184;      /* +0x184 its low half goes to the stat block's second short (message 0x86; verified use) */
    char unknown_188[0x04];
    int path_state;              /* +0x18c -1: the pending actions end in state 1, else state 0x29 (verified use: player_run_pending_actions; meaning open) */
    int saved_190;               /* +0x190 saved by player_serialize (open) */
    unsigned int sight_near;     /* +0x194 message 0x46 stores it in the stat block's +0x14 (verified use; role inferred) */
    unsigned int sight_far;      /* +0x198 message 0x46: stat block +0x1c (verified use; role inferred) */
    unsigned int hit_colour;     /* +0x19c packed 0x00RRGGBB: player_on_hit scales it for the hit sparks' colour (verified use; role inferred) */
    char unknown_1a0[0x04];
    float field_1a4;             /* +0x1a4 answered to message 0x74 (verified use; role open) */
    char unknown_1a8[0x0c];
    void *script;                /* +0x1b4 pending script action list, 0 none (verified: player_end_state) */
    int script_count;            /* +0x1b8 actions in the list (verified: script_run_actions argument) */
    int script_cursor;           /* +0x1bc the cursor script_run_actions advances (verified) */
    unsigned int script_flags;   /* +0x1c0 bit 0: run the path node's actions when the list ends (verified use) */
    char unknown_1c4[0x04];
    float drain_gauge;           /* +0x1c8 hit type 9 takes damage x 1/30 x 0.01 off it; at 0 or less actor flags2 bit 2 is set (verified use; role open) */
    char unknown_1cc[0x04];
    float step_radius;           /* +0x1d0 the radius / speed the path-walk and path-run states pass (path_step_walk, path_step_run; verified use) */
    int weapon_type;             /* +0x1d4 the held weapon's type (verified) */
    Actor *follow_actor;         /* +0x1d8 the actor state command 14 names (alive, radius above 0); 0 none (verified store: player_change_state; use open) */
    Weapon *weapon;              /* +0x1dc the held weapon actor, 0 none (verified) */
    Actor *listener;             /* +0x1e0 the actor message 0x32 registers; message 0x33 is forwarded to it (verified) */
    Actor *item;                 /* +0x1e4 the item being picked up, used or put down by states 6, 7, 0x20-0x25 (verified use; role inferred) */
    float ladder_timer;          /* +0x1e8 counts down 1 per update while the ladder clip 0xd0 plays; gravity returns at 0 (verified use; unit open) */
    int wait_trigger;            /* +0x1ec trigger that ends the wait state 0x13; 0 none (verified: trigger_get) */
    unsigned int wait_flags;     /* +0x1f0 states 0x13 / 0x14: bit 1 stops message 0x89 from ending the wait (verified use; role inferred) */
    int saved_1f4;               /* +0x1f4 saved by player_serialize (open) */
    int last_hit_type;           /* +0x1f8 the type (second word) of the last hit, message 10 (verified: player_on_hit; as Npc.last_damage_type) */
    char unknown_1fc[0x08];
    int voice_over;              /* +0x204 the voice-over handle state 0x14 waits on (voice_over_is_playing; verified) */
    int armed;                   /* +0x208 nonzero: armed clips are used (player_clip_armed; inferred meaning) */
    int upper_request;           /* +0x20c upper-body draw (1) / holster (2) request; 3 after a holster (verified) */
    int field_210;               /* +0x210 cleared when he dies (verified; role open) */
    char unknown_214[0x10];
    int saved_224;               /* +0x224 saved by player_serialize; armour charges: each hit uses one up while nonzero (verified use: player_on_hit) */
    unsigned int saved_228;      /* +0x228 saved; its low half goes to the stat block's second short on load (verified; meaning open) */
    char unknown_22c[0x04];
    int armour_sound;            /* +0x230 played when a charge absorbs a hit (verified use: player_on_hit; role inferred) */
    char unknown_234[0x34];
    unsigned short *stats;       /* +0x268 stat block (NpcStats in npc.h; its first two shorts are written on load; verified) */
    short health;                /* +0x26c hit points; positive = alive (verified: actor_alive, player_fire; same field as Actor.health) */
    char unknown_26e[0x02];
    int state;                   /* +0x270 player state (player-rules.md) */
    int state_return;            /* +0x274 the state to go back to (verified) */
    char unknown_278[0x04];
    Actor *target;               /* +0x27c the aim target (verified: sent in message 0x57) */
    /* +0x280 the point the player's walk (state 0x31) and run (0x36) states head for; the four
     * bytes after the point are open (verified use: the word path.h's ACTOR_MOVE_TARGET names,
     * as Npc.move_target) */
    char move_target[0x10];
    void *path_node_prev;        /* +0x290 a path node: message 0x2b runs its actions (mask 8) when the node is out of reach (verified use; role inferred) */
    int path_node;               /* +0x294 index of the path node whose actions run when the pending list ends (verified use) */
} Player;

/* Upper-body machine modes, AnimState +0x64 (the port's player-rules.md). */
#define UPPER_HOLD     1
#define UPPER_RESTART  2
#define UPPER_AIM      3
#define UPPER_FIRE     0xb
#define UPPER_DRAW     0x16
#define UPPER_RELOAD_PENDING 0x18
#define UPPER_RELOAD   0x19

/* Player states used here (player-rules.md). */
#define PLAYER_IDLE        1
#define PLAYER_UPPER_ONCE  0x12
#define PLAYER_SCRIPTED    0xc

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
/* The talk record at 0x2b8940 as the lip-sync state (talk_active is its first word; verified: messages 0x3c, 0x43, 0x82). */
extern LipSync talk_lip AT(0x2b8940);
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
int player_start_clip_unless_playing(Player *p, int a1, int a2);   /* 0x137568 */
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
#define PLAYER_LADDER_STATE 0x10
#define PLAYER_FINE_LEFT    0xd    /* states player_fine_move sets (verified) */
#define PLAYER_FINE_RIGHT   0xe
#define ACTOR2_STEPPED 0x40000     /* actor flags2: set by player_dodge_step before it moves the player (open meaning) */

/* Weapon mode_flags bit 0x1000: the weapon shoots; clear: a scoped weapon (verified use in player_fire; names inferred). */
#define WEAPON_MODE_SHOOTS 0x1000

extern float dodge_vector[3] AT(0x2b8960);      /* one dodge's total move; a sixth is taken per update (verified use: player_dodge_step) */
extern float lockon_move_vector[3] AT(0x2b8970);   /* cleared by player_aim_input when the lock-on move is off (open) */
extern float scope_forward[3] AT(0x2b8990);     /* x and z used as the player's facing when the scope view ends (verified use; y ignored) */
extern int player_scope_pending_end AT(0x40f73c);   /* player_scope_camera_end restores the camera when set (open) */
extern int player_scope_view_flag AT(0x40f740); /* cleared by the scope end and by player_aim_input (open) */
extern int guided_projectile AT(0x40f784);      /* the guided projectile (an Actor *) the scope view follows; nonzero makes a scoped weapon enter the scope view, passed as the first int to player_scope_camera (inferred; was named player_scope_zoom) */
extern int player_aim_flag_730 AT(0x40f730);    /* cleared by player_aim_input (open) */
extern int player_aim_flag_774 AT(0x40f774);    /* cleared by player_aim_input (open) */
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
Actor *player_find_lock_target(Player *p, Actor *prefer, int mode, int flag);   /* 0x13b060 */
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
extern char weapon_disabled_texts[] AT(0x3bdc00);   /* the table string_lookup reads the "this weapon is disabled" texts from (verified use: player_try_fire) */

/* A state command (player_change_state's second argument), as npc.h's
 * NpcCommand; only the words read. */
typedef struct PlayerCommand {
    char unknown_00[0x0c];
    int state;                   /* +0x0c the state wanted (verified) */
    int weapon_type;             /* +0x10 state 0xf and 0x26: the weapon type to draw; 0 puts it away (verified) */
    int actor_index;             /* +0x14 state 0xe: declared actor index; -1 none (verified) */
    float radius;                /* +0x18 state 0xe: the distance to keep; must be above 0 (verified) */
    unsigned int count;          /* +0x1c states 3, 10, 0x13: the wait / pull count, stored as a float in Player.ladder_timer (verified) */
} PlayerCommand;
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
    float unknown_0c;            /* +0x0c never written by the constructor (open) */
    RwV3d offset;                /* +0x10 the offset in the hand's frame (inferred) */
    float unknown_1c;            /* +0x1c never written by the constructor (open) */
} GripRow;
void weapon_grip_table_init(void);                /* 0x140850: static constructor of player_grip_table */

extern RwV3d scope_start_velocity AT(0x412c50);   /* zeroed once, then copied to the player's velocity (+0xf0) when the scope view starts (verified use: player_fire_shot; role inferred) */
extern RwMatrix scope_base_view AT(0x412c70);    /* the scope view's starting orientation, from the player's (or his target's) facing; the view turns from it by the yaw and pitch (verified use: player_fire_shot) */
RwV3d *camera_right_vector(RwV3d *out, Camera *camera);   /* 0x1a0648 */
void light_set_shot_flag(void);                          /* 0x152160 */
#endif

/* ---- batch 34 (matching run) ---- */
void player_init_tuning_tables(void);                    /* 0x136700 */
void player_init(Player *p);                             /* 0x1370d8 */
void player_delete(Player *p);                           /* 0x137200 */
void player_free(void);                                  /* 0x137208 */
void player_orient_to_direction(Actor *actor, RwV3d *direction, RwV3d *up);   /* 0x13bd40: the third argument is passed by player_scope_camera and never read (verified) */
extern RwV3d missile_start_velocity AT(0x412c40);   /* zeroed once, then copied to the guiding player's velocity (+0xf0) when the missile view starts (verified use: player_scope_camera; role inferred) */
