/* script_actions.h: what script_run_actions 0x1c8ab8 (the script action
 * dispatcher) uses that no other header declares. Labels: verified,
 * inferred, open. */
#ifndef SCRIPT_ACTIONS_H
#define SCRIPT_ACTIONS_H
#include "rlh.h"
#include "actor.h"
#include "camera.h"

/* Globals. */
extern int script_choice_result AT(0x4105a0);    /* the pad button the last "wait for a choice" action (0x5f) took, 0 none; action 8 tests it against a mask (verified use) */
extern int save_game_flag AT(0x41059c);          /* nonzero: action 0x4c leaves the checkpoint timer alone (verified use, role open) */
extern int checkpoint_timer AT(0x4105c0);        /* action 0x4c sets it to 60 unless save_game_flag (verified store, role open) */
extern int cutscene_voice_blocked AT(0x4102f8);  /* nonzero: actions 0x48 and 0x49 do nothing (verified use, role open) */
extern int script_toggle_34212c AT(0x34212c);    /* action 0x20 sets it to (argument == 0) (verified store, role open) */
extern char *script_action_names[] AT(0x3938a0); /* the name of each action id, printed by the dispatcher's debug line (verified) */
extern char script_texts[] AT(0x410768);         /* the table action 0x33 reads message-box text from with string_lookup (inferred) */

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
void oneshot_prefetch(int sound, Actor *actor, int a2); /* 0x1913e8 */
void actor_move_to_point(Actor *actor, int *args);      /* 0x193f40 */
void actor_play_anim(Actor *actor, int clip, int a2, int *args);   /* 0x193fb0 */
void actor_set_chase_stick_steering(int enable);        /* 0x194c48 */
void actor_set_position(Actor *actor, RwV3d *to, RwV3d *from);   /* 0x18d120 */
void boss_health_bar_set(Actor *actor);                 /* 0x16fc78 */
void boss_health_bar_set_max(int max);                  /* 0x16fc80 */
void formation_set_data(int a0, int a1, float f);       /* 0x126810 */
void motion_blur_set(float a, float b);                 /* 0x1ba0f8 */
void set_follow_distance(float a, float b, float c, float d);   /* 0x19a790 */
void shield_effect_attach(float a, float b, Actor *actor, void *atomic, unsigned int colour, int c);   /* 0x1b9e28 */
void static_set(int id, float *a, float *b, int c, float f);   /* 0x1ba050 */
int voice_fx_on(int handle);                            /* 0x160b50 */
int voice_over_play_handle(int id, int a1, int owner) AT(0x155b70);   /* voice_over_play 0x155b70, whose result (the sound handle) action 0x48 uses; the other headers declare it void (verified) */
void body_set_collision_param(Actor *actor, int flag);  /* 0x1a93f8 */
void body_enable_collision(Actor *actor);               /* 0x1a9428 */
void player_set_weapon_enabled(int weapon, int a1, int a2);   /* 0x140818 */
void journal_add_email(int a0, int a1, int a2);         /* 0x17a3c0 */
void player_set_breathing(int a0, int a1, int a2);      /* 0x137078 */
void oneshot_play_prefetched(int slot);                 /* 0x1914c8 */
void camera_set_shake_enabled(Camera *camera, int flag);   /* 0x1a0718 */
#endif
