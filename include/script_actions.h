/* script_actions.h: what script_run_actions 0x1c8ab8 (the script action
 * dispatcher) uses that no other header declares. Labels: verified,
 * inferred, open. */
#ifndef SCRIPT_ACTIONS_H
#define SCRIPT_ACTIONS_H
#include "rlh.h"
#include "sound.h"
#include "actor.h"
#include "camera.h"
#include "path.h"   /* PathAction */

/* Globals. */
extern int script_choice_result AT(0x4105a0);    /* the pad button the last "wait for a choice" action (0x5f) took, 0 none; action 8 tests it against a mask (verified use) */
extern int save_game_flag AT(0x41059c);          /* nonzero: action 0x4c leaves the checkpoint timer alone (verified use, role open) */
extern int checkpoint_timer AT(0x4105c0);        /* action 0x4c sets it to 60 unless save_game_flag (verified store, role open) */
extern int cutscene_voice_blocked AT(0x4102f8);  /* nonzero: actions 0x48 and 0x49 do nothing (verified use, role open) */
extern int script_toggle_34212c[] AT(0x34212c);    /* action 0x20 sets the first to (argument == 0) (verified store, role open); an array or a struct, by how its address is built (inferred) */
extern char *script_action_names[] AT(0x3938a0); /* the name of each action id, printed by the dispatcher's debug line (verified) */
extern char *script_texts[] AT(0x410768);         /* the table action 0x33 reads message-box text from with string_lookup (inferred) */

/* Callees the headers do not declare (arguments from the dispatcher's calls: verified). */
int cnd_test_actor_attacked(Actor *actor, int *args);   /* 0x1c87c8 */
int cnd_test_actor_health(Actor *actor, int *args);     /* 0x1c8680 */
int cnd_test_damage_type(Actor *actor, int *args);      /* 0x1c82c8 */
void script_load_world_section(int section, int previous);   /* 0x1c8a40 */
void portals_update(void);                              /* 0x1e94c8 */
void section_unload(int section);                       /* 0x1e8ee8 */
void section_request_load(int section);                 /* 0x1e8610 */
void decal_clear_jump(void);                            /* 0x1df3d8 */
void oneshot_clear_prefetched(int slot);                /* 0x191530 */
void actor_move_to_point(Actor *actor, PathAction *action);   /* 0x193f40: script action 66: the actor's move target := path point `action->point`, then message 0x1c (verified: its definition); the caller passes the action's words from +4 */
void actor_play_anim(Actor *actor, int anim, int flag, void *extra);   /* 0x193fb0 (verified: definition; flag picks message 0x1e over 0x1d) */
void actor_set_chase_stick_steering(int enable);        /* 0x194c48 */
void actor_set_position(Actor *actor, RwV3d *position, RwMatrix *matrix);   /* 0x18d120: copies the matrix's three rows into the actor (+0x60, +0x70, +0x80), then calls 0x194b10 and body_sync_to_actor (verified: the disassembly reads a2 only; what a1 does is open) */
void formation_set_data(int a0, int a1, float f);       /* 0x126810 */
void motion_blur_set(float a, float b);                 /* 0x1ba0f8 */
void set_follow_distance(float a, float b, float c, float d);   /* 0x19a790 */
void shield_effect_attach(Actor *actor, void *atomic, float a, unsigned int colour, float b, int c);   /* 0x1b9e28: this order fits every caller's argument moves (verified 2026-12-24: script_run_actions needs it, the other two and the function itself match with it) */
void static_set(int id, float *a, float *b, int c, float f);   /* 0x1ba050 */
void body_set_collision_param(Actor *actor, int flag);  /* 0x1a93f8 */
void player_set_weapon_enabled(int weapon, int a1, int a2);   /* 0x140818 */
void journal_add_email(int a0, int a1, int a2);         /* 0x17a3c0 */
void player_set_breathing(int a0, int a1, int a2);      /* 0x137078 */
void oneshot_play_prefetched(int slot);                 /* 0x1914c8 */
#endif
