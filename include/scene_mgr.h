/* scene_mgr.h: the scene manager actor (struggle / bars minigame scenes)
 * of 0x1411d8-0x141ab0. Offsets are from the disassembly (verified)
 * unless marked; roles are inferred from the code only. */
#ifndef SCENE_MGR_H
#define SCENE_MGR_H
#include "rlh.h"
#include "actor.h"

/* The scene manager: an Actor, then its data block from +0x168. */
typedef struct SceneMgr {
    Actor actor;
    char actor_size_check[0x168 - sizeof(Actor)];   /* zero bytes today: a compile-time check that Actor has not grown past
                                                * +0x168 (verified) */
    char unknown_168[0x14];      /* +0x168 script words 0 to 4; the scene manager does not read them (verified:
                                  * scene_mgr_start, scene_mgr_update, hud_minigame_draw) */
    int run_trigger;             /* +0x17c trigger that keeps the scene running; cleared at its end (verified use: scene_mgr_update) */
    int start_trigger;           /* +0x180 trigger set to 1 when started in mode 1 (verified) */
    int cancel_trigger;          /* +0x184 set to 1 when the scene is cancelled by pad button 0x800 or runs out of time with no retry (verified use) */
    int retry_on_timeout;        /* +0x188 bars: nonzero restarts the bars when time runs out (inferred) */
    int mode;                    /* +0x18c 1 set a trigger, 2 struggle, 3 bars (verified use in scene_mgr_start) */
    int decl_a;                  /* +0x190 declaration index of actor a (verified) */
    int decl_b;                  /* +0x194 of actor b (verified) */
    int decl_c;                  /* +0x198 of actor c (verified) */
    int message_value;           /* +0x19c sent as word 3 of message 0x47 (verified) */
    int struggle_add;            /* +0x1a0 added to the struggle count per button 0x40 press (verified use) */
    int struggle_decay;          /* +0x1a4 (word 15) taken off the struggle count at every HUD draw (verified use: hud_minigame_draw) */
    int struggle_goal;           /* +0x1a8 struggle succeeds when the count reaches this (verified use) */
    int struggle_bar_width;      /* +0x1ac (word 17) the struggle meter's bar width in pixels (verified use: hud_minigame_draw) */
    int bar_range;               /* +0x1b0 bar random value is rand() % (this - 10) (verified use; role inferred) */
    float bar_zone_start[4];     /* +0x1b4 fraction of bar_range where the zone starts (inferred) */
    float bar_zone_length[4];    /* +0x1c4 fraction of bar_range the zone covers (inferred) */
    int bar_value;               /* +0x1d4 copied to every bar's second word (verified use) */
    int bar_value_rest[3];       /* +0x1d8 words 28 to 30: bars 1 to 3's lowest speed, after bar_value (bar 0's)
                                  * (verified: scene_mgr_update) */
    int bar_value_to[4];         /* +0x1e4 the other end the bar's speed is re-rolled towards (verified use) */
    unsigned int bar_count;      /* +0x1f4 number of bars (verified) */
    float time_limit;            /* +0x1f8 seconds the bars scene lasts (verified use) */
    Actor *actor_a;              /* +0x1fc (verified) */
    Actor *actor_b;              /* +0x200 0 when the same as a (verified) */
    Actor *actor_c;              /* +0x204 0 when the same as a (verified) */
    int struggle_count;          /* +0x208 (verified use: grows per press) */
    int struggle_progress;       /* +0x20c compared with struggle_goal (verified use) */
    int bar_index;               /* +0x210 the bar being tested (verified use) */             /* +0x210 cleared by bars_reset (open) */
    int bar_direction[4];        /* +0x214 each bar's marker direction, 1 or -1 (verified: scene_mgr_bars_reset,
                                  * scene_mgr_update) */
    int bar_speed[4];            /* +0x224 each bar's marker speed per update (verified: scene_mgr_bars_reset,
                                  * scene_mgr_update) */
    int bar_position[4];         /* +0x234 each bar's marker position on the track, random at reset (verified:
                                  * scene_mgr_update, hud_minigame_draw) */
    float bars_time;             /* +0x244 seconds elapsed in the bars scene; cleared by bars_reset (verified) */
    int started;                 /* +0x248 set to 1 by scene_mgr_start (verified) */
} SceneMgr;

/* The struggle flag: set when the struggle clip is past half, cleared when it ends (verified use). */
extern int scene_struggle_flag AT(0x40f818);
/* The bars scene manager running (verified: set by scene_mgr_update in mode 3). */
extern SceneMgr *scene_bars_current AT(0x40f81c);
void scene_mgr_update(SceneMgr *mgr);              /* 0x141560 */

/* The scene manager that started (verified: set by scene_mgr_start). */
extern SceneMgr *scene_mgr_current AT(0x40f810);

int actor_alive(Actor *actor);                     /* 0x1411e0: non-null, health above 0 and flag bit 0 clear */
void scene_mgr_instant_hook(void);                 /* 0x1411d8 */
void scene_mgr_bars_reset(SceneMgr *mgr);          /* 0x141338 */
void scene_mgr_struggle_step(SceneMgr *mgr, int a1);   /* 0x141208 */
void scene_mgr_start(SceneMgr *mgr);               /* 0x1413f8 */
int scene_mgr_message(Actor *actor, int a1, int message, void *data, void *data2);   /* 0x141a90 */

void scene_mgr_init(Actor *actor);                 /* 0x141558: empty */
void scene_mgr_release(Actor *actor);              /* 0x141a88: clears scene_mgr_current (verified) */
#endif
