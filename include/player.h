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
#include "maths.h"

/* The player: an Actor, then his data block from +0x168. */
typedef struct Player {
    Actor actor;
    char unknown_pad[0x168 - sizeof(Actor)];   /* a negative size here means Actor grew past +0x168 */
    char unknown_168[0x14];
    int saved_17c;               /* +0x17c saved by player_serialize (open) */
    unsigned int saved_180;      /* +0x180 saved; its low half goes to the stat block's first short on load (verified; meaning open) */
    char unknown_184[0x0c];
    int saved_190;               /* +0x190 saved by player_serialize (open) */
    char unknown_194[0x20];
    void *script;                /* +0x1b4 pending script action list, 0 none (verified: player_end_state) */
    char unknown_1b8[0x1c];
    int weapon_type;             /* +0x1d4 the held weapon's type (verified) */
    char unknown_1d8[0x04];
    Weapon *weapon;              /* +0x1dc the held weapon actor, 0 none (verified) */
    char unknown_1e0[0x14];
    int saved_1f4;               /* +0x1f4 saved by player_serialize (open) */
    char unknown_1f8[0x10];
    int armed;                   /* +0x208 nonzero: armed clips are used (player_clip_armed; inferred meaning) */
    int upper_request;           /* +0x20c upper-body draw (1) / holster (2) request; 3 after a holster (verified) */
    char unknown_210[0x14];
    int saved_224;               /* +0x224 saved by player_serialize (open) */
    unsigned int saved_228;      /* +0x228 saved; its low half goes to the stat block's second short on load (verified; meaning open) */
    char unknown_22c[0x3c];
    unsigned short *stats;       /* +0x268 stat block (NpcStats in npc.h; its first two shorts are written on load; verified) */
    char unknown_26c[0x04];
    int state;                   /* +0x270 player state (player-rules.md) */
    int state_return;            /* +0x274 the state to go back to (verified) */
    char unknown_278[0x04];
    Actor *target;               /* +0x27c the aim target (verified: sent in message 0x57) */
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

#endif
