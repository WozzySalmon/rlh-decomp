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
#include "camera.h"
#include "maths.h"

/* The player: an Actor, then his data block from +0x168. */
typedef struct Player {
    Actor actor;
    char unknown_pad[0x168 - sizeof(Actor)];   /* a negative size here means Actor grew past +0x168 */
    char unknown_168[0x14];
    int saved_17c;               /* +0x17c saved by player_serialize (open) */
    unsigned int saved_180;      /* +0x180 saved; its low half goes to the stat block's first short on load (verified; meaning open) */
    char unknown_184[0x08];
    int path_state;              /* +0x18c -1: the pending actions end in state 1, else state 0x29 (verified use: player_run_pending_actions; meaning open) */
    int saved_190;               /* +0x190 saved by player_serialize (open) */
    char unknown_194[0x20];
    void *script;                /* +0x1b4 pending script action list, 0 none (verified: player_end_state) */
    int script_count;            /* +0x1b8 actions in the list (verified: script_run_actions argument) */
    int script_cursor;           /* +0x1bc the cursor script_run_actions advances (verified) */
    unsigned int script_flags;   /* +0x1c0 bit 0: run the path node's actions when the list ends (verified use) */
    char unknown_1c4[0x10];
    int weapon_type;             /* +0x1d4 the held weapon's type (verified) */
    char unknown_1d8[0x04];
    Weapon *weapon;              /* +0x1dc the held weapon actor, 0 none (verified) */
    char unknown_1e0[0x08];
    float ladder_timer;          /* +0x1e8 counts down 1 per update while the ladder clip 0xd0 plays; gravity returns at 0 (verified use; unit open) */
    char unknown_1ec[0x08];
    int saved_1f4;               /* +0x1f4 saved by player_serialize (open) */
    char unknown_1f8[0x10];
    int armed;                   /* +0x208 nonzero: armed clips are used (player_clip_armed; inferred meaning) */
    int upper_request;           /* +0x20c upper-body draw (1) / holster (2) request; 3 after a holster (verified) */
    char unknown_210[0x14];
    int saved_224;               /* +0x224 saved by player_serialize (open) */
    unsigned int saved_228;      /* +0x228 saved; its low half goes to the stat block's second short on load (verified; meaning open) */
    char unknown_22c[0x3c];
    unsigned short *stats;       /* +0x268 stat block (NpcStats in npc.h; its first two shorts are written on load; verified) */
    short health;                /* +0x26c hit points; positive = alive (verified: actor_alive, player_fire; same field as Actor.health) */
    char unknown_26e[0x02];
    int state;                   /* +0x270 player state (player-rules.md) */
    int state_return;            /* +0x274 the state to go back to (verified) */
    char unknown_278[0x04];
    Actor *target;               /* +0x27c the aim target (verified: sent in message 0x57) */
    char unknown_280[0x14];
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
 * alternate allowed, then a word that is not saved (verified: player_serialize
 * packs the first two as bits; the port's player_set_weapon_enabled). */
typedef struct WeaponEnableRow { int primary; int alternate; int unknown_08; } WeaponEnableRow;
extern WeaponEnableRow weapon_enabled[WEAPON_TYPE_COUNT] AT(0x2b8850);
extern int player_switch_lock AT(0x40f7cc);   /* saved by player_serialize: "the switch lock" of the port's notes (open) */
int journal_serialize(char *buffer, int mode);           /* 0x17a498 */
int inventory_find(int item);                            /* 0x1b4278 (script.h declares it too) */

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
int actor_upper_clip_frame(Actor *actor);                /* 0x192120 */
int actor_upper_done(Actor *actor);                      /* 0x192130 */
int actor_upper_event(Actor *actor);                     /* 0x192190 */
float rand_bell(void);                                   /* 0x1cf778: -1..1, bell-shaped */
void vec_rotate_y_table(RwV3d *v, float angle);          /* 0x1e2220 */
int hit_side(RwV3d *pos, RwV3d *a, RwV3d *b, RwV3d *other_pos, int arg);   /* 0x1a3a38 */
void matrix_copy_rows(void *frame, float *out);          /* 0x1cfd90 */
void *anim_find_frame_by_id(AnimState *anim, int id);    /* 0x19cf88 */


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
extern int player_scope_zoom AT(0x40f784);      /* nonzero: a scoped weapon enters the scope view, passed as the first int to player_scope_camera (open) */
extern int player_aim_flag_730 AT(0x40f730);    /* cleared by player_aim_input (open) */
extern int player_aim_flag_774 AT(0x40f774);    /* cleared by player_aim_input (open) */
extern int player_fire_held AT(0x40f71c);       /* set while a fire button is down, cleared otherwise (open) */
extern int player_fire_held2 AT(0x40f720);      /* cleared with it when no fire button is down (open) */
extern int player_fine_move_enabled AT(0x40f7b8);   /* nonzero: player_aim_input lets player_fine_move turn him (open) */
extern float lock_grace AT(0x40f7bc);           /* seconds a lost lock target is kept, up to 0.5 (verified use) */
extern Actor *lock_last_target AT(0x40f7c0);    /* the last locked target (verified use) */
extern float lock_clear_clock AT(0x40f7c4);     /* time (seconds) of the previous press of button 0x800 (verified use) */
extern int scope_camera_restored AT(0x40f804);  /* set to 1 whenever the scope view puts the camera back (open) */
extern float default_view_window AT(0x411204);  /* the window camera_set_view_window gets back (open) */
extern RwV3d scope_saved_eye AT(0x412c60);      /* the camera position saved when the scope view began (inferred) */
extern float scope_saved_view[4][4] AT(0x412cb0);   /* the view matrix saved then (inferred) */

void camera_place_at_point(Camera *camera, RwV3d *point);   /* 0x1a03a0 */
void matrix_copy(void *to, void *from);                 /* 0x1b79f8 */
void actor_place_oriented(Actor *actor, RwV3d *pos, RwV3d *forward, RwV3d *up);   /* 0x18d1a8 */
void light_clear_shot_flag(void);                       /* 0x152170 */
void actor_enable_gravity(Actor *actor);                /* 0x18d100 */
void player_equip_weapon(Player *p, Weapon *weapon);    /* 0x138ab8 */
void actor_set_body_position(Actor *actor, RwV3d *to);  /* 0x194b10 */
void path_node_run_actions(Actor *actor, int node);     /* 0x1c7598 */
Actor *actor_find_target(Player *p, int cls, Actor *prefer, int flag, float angle, float range);   /* 0x196048 */
int player_scope_camera(float fov, int zoom, int a1);   /* 0x13bea0 */
int player_fire_shot(Player *p, int a1, RwV3d *segment, float range);   /* 0x13c6b0: segment is {from, to} */
void player_lockon_move(Player *p, int flags);          /* 0x13b368 */
int actor_turn(Player *p, int flags);                   /* 0x13d570 */
void actor_rotate_y(Actor *actor, int steps);           /* 0x110040 */
void player_fine_move(Player *p, int flags);            /* 0x13d320 */
Actor *player_find_lock_target(Player *p, Actor *prefer, int mode, int flag);   /* 0x13b060 */
int player_fire_button_state(void);                     /* 0x13b040 */
void player_scope_camera_end(void);                     /* 0x13cf80 */
float heading_step_down(float from, float to, float rate);   /* 0x13d408 */
float heading_step_up(float from, float to, float rate);     /* 0x13d4b0 */
float fmodf(float x, float y) AT(0x282ac0);

#endif
