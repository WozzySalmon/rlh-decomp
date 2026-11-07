/* level.h: the level update (level_change) and the functions and globals it
 * runs through. Addresses from the disassembly (verified); roles inferred. */
#ifndef LEVEL_H
#define LEVEL_H
#include "rlh.h"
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
void state_leave(void);                               /* 0x1b6c38 */
void level_load(void);                                /* 0x1b69b8 */
void bitmap_slot_free(int a0, int a1);                /* 0x1e09c0 (args inferred) */
void pad_state_snapshot_save(void);                   /* 0x157e78 */
int fade_done(void);                                  /* 0x1d1740 */
void state_tick(void);                                /* 0x1b6ec0 */
void script_level_leave_effects(void);                /* 0x1c7450: sparks_update then fx_emitters_update (match-log.md) */
void bolts_update(float seconds);                     /* 0x186098 */
void music_cues_update(void);                         /* 0x1d8e68 */
void collision_update(void);                          /* 0x1a7960 */
void ring_fx_update_jump(void);                       /* 0x1d1ef0 */
void actors_delete_level(void);                       /* 0x18bed8 */
void actors_free_deleted(void);                       /* 0x18bf90 */
void shield_flash_timers_update(void);                /* 0x1b9ad8 */
void wave_update(void);                               /* 0x186440 */
void matanim_flip_update(void);                       /* 0x14fbe0 */
void matanim_update(void);                            /* 0x1517f8 */
void death_push(void);                                /* 0x170840 */
void stream_read_range_finish(void);                  /* 0x1d9318 */

#endif
