/* level.h: the level update (level_change) and the functions and globals it
 * runs through. Addresses from the disassembly (verified); roles inferred. */
#ifndef LEVEL_H
#define LEVEL_H
#include "rlh.h"
#include "input.h"
#include "bolt.h"
#include "camera.h"
#include "state.h"
#include "path.h"
#include "screen.h"
#include "actor_update.h"
#include "trigger.h"

/* game_view (camera.h) is the RenderWare camera: +0x80 and +0x84 are its near
 * and far distances, and level_change writes the fog constants at +0x8c and
 * +0x90 (verified; see research/match-log.md). */
#define GAME_VIEW_FIELD(type, offset) (*(type *)((char *)game_view + (offset)))

/* The two floats the fog constants are made from (0x410310 and 0x410314; the
 * depth range, roles inferred). */
extern float view_depth_max AT(0x410310);
extern float view_depth_min AT(0x410314);

/* Set when a level load asks for the level's opening movie; level_change plays
 * "fmv/Ch0/ProA10By.pss" once and clears it (verified). */
extern int level_opening_movie AT(0x40fd0c);

/* Counts the level updates, every call (verified). */
extern int level_update_counter AT(0x410450);

/* A global word read or written by an assembler macro naming it (the
 * assembler builds the address at each use). level_change must keep no
 * address in a saved register: its frame has to be the original's 0x10 bytes,
 * since callees store pointers into it that the checker compares (verified:
 * the first try, with a frame of 0x70, differed at update 0). */
#define LOAD_WORD(name) ({ int word_; __asm__ __volatile__("lw %0, " #name : "=r"(word_) : : "memory"); word_; })
#define STORE_WORD(name, value) __asm__ __volatile__("sw %z0, " #name : : "rJ"(value) : "memory")
#define ADDRESS_OF(name) ({ const char *address_; __asm__ __volatile__("la %0, " #name : "=r"(address_)); address_; })

/* The strings level_change uses, at their addresses in the original. */
extern const char level_change_format[] AT(0x3fa020);    /* "Change to level %s" */
extern const char level_opening_movie_name[] AT(0x3fa038);   /* "fmv/Ch0/ProA10By.pss" */

void level_change(void);                              /* 0x1adc70: one update of the level (the checker's entry) */
void *level_alloc(int size);                          /* 0x1adaa0: mem_alloc_tracked(size) with layer 0 pushed, then popped (verified from the words) */
void level_free(void *block);                         /* 0x1adae8: mem_free_tracked(block) with layer 0 pushed, then popped (verified from the words) */
void frame_draw_world(void);                          /* 0x1ad7f8: draws the world once (name from the export; role inferred) */
void actor_draw_pass(int pass);                       /* 0x18e618: one pass of the actors' draw over the actor pool: pass 0 the opaque actors (marking the near-camera ones), 1 the near-camera ones additively, 2 the fading and special-pipeline ones, 3 the cross-faded ones */
void actor_draw(Actor *actor, int pass);              /* 0x18eb30: draws one actor in the given pass (arguments from actor_draw_pass's call) */
int actor_near_camera(Actor *actor);                  /* 0x18e388: nonzero when the actor is close enough to the camera to be drawn as the additive ghost (result tested by actor_draw_pass) */
extern int actor_draw_debug_cubes AT(0x410118);       /* nonzero: actor_draw draws every actor's kind-coloured debug cube and clears its flag 0x200; nothing in the game code writes it (verified: one reader) */
int game_main_tick(void);                             /* 0x1adec8: one pass of the game's main loop; always returns 1 (verified from the words) */
void game_init_hook(void);                            /* 0x1adf90: empty (verified) */
void state_leave(void);                               /* 0x1b6c38 */
void level_load(void);                                /* 0x1b69b8 */
int fade_done(void);                                  /* 0x1d1740 */
void state_tick(void);                                /* 0x1b6ec0 */
void script_level_leave_effects(void);                /* 0x1c7450: sparks_update then fx_emitters_update (match-log.md) */
void music_cues_update(void);                         /* 0x1d8e68 */
void collision_update(void);                          /* 0x1a7960 */
void ring_fx_update_jump(void);                       /* 0x1d1ef0 */
void actors_delete_level(void);                       /* 0x18bed8 */
void actors_free_deleted(void);                       /* 0x18bf90 */
void wave_update(void);                               /* 0x186440 */
void death_push(void);   /* 0x170840 */

/* Callees of level_load 0x1b69b8 and state_leave 0x1b6c38 (arguments as the two functions pass them; the addresses are in the comments; roles inferred from the export's names). */
int save_get_load_mode(void);                          /* 0x1cc760: 3 or 4 when a save is being loaded in a way that skips the level data (inferred) */
void screens_level_load(void);                         /* 0x172e80 */
void screens_leave_all(void);                          /* 0x172d98 */
void screens_init(void);                               /* 0x172df8 */
int sound_get_status_block(void *out);                 /* 0x15e9a0: copies the sound status block (96 bytes) to out; -4 when sound is off (verified: disassembly) */
void effects_stop_all(void);                           /* 0x17d1d8 */
int effect_follow_clear(void);                         /* 0x17c2c8: returns 0 (verified) */
int effect_follow_reset(void);                         /* 0x17c300: returns 0 (verified) */
int motion_blur_create_raster(void *view);             /* 0x1ba760: level_load passes game_view; 1 when made, 0 on failure (verified) */
int motion_blur_destroy_raster(void);                  /* 0x1ba848: 1 when there was a raster to destroy, else 0 (verified) */
void script_effects_reset(void);                       /* 0x1c7470 */
void ring_fx_clear_jump(void);                         /* 0x1d1f00 */
void hud_level_setup(void);                            /* 0x172c18 */
void actor_sound_slots_clear(void);                    /* 0x1954c0 */
void actor_sound_slots_stop(void);                     /* 0x1954f0 */
void player_enable_all_weapons(void);                  /* 0x1407d0 */
void player_clear_breathing(void);                     /* 0x1407b8 */
void creature_level_reset(void);                       /* 0x1250f0 */
void squad_load(void);                                 /* 0x126020 */
void vermin_reset_all(void);                           /* 0x1425d0 */
void egg_reset_all(void);                              /* 0x130478 */
void scriptent_set_creature_cap(void);                 /* 0x102bf0 */
void matanim_level_load_hook_noop(int state);          /* 0x14ff38: empty; level_load passes the new game state */
void level_persist_restore(int state);                 /* 0x1cca10 */
void level_persist_store(int state, int next_state);   /* 0x1ccbc8: level_leave passes the state being left and the one requested */
void shadow_register(void);                            /* 0x153088 */
int model_growth_table_clear(void);                    /* 0x1815e8: returns 0 (verified) */
void sound_stop_all_and_queue(int a0);                 /* 0x155e08: state_leave passes 0 */
int strings_free_level(void);                          /* 0x1de620: returns its loop index, -1 (verified) */
void effects_shutdown(void);                           /* 0x17d328 */
void model_group_free(int model);                      /* 0x1c09f0 */
void model_groups_free_all(void);                      /* 0x1c0a60 */

#endif
