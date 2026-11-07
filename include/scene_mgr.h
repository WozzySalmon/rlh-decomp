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
    char unknown_pad[0x168 - sizeof(Actor)];   /* a negative size here means Actor grew past +0x168 */
    char unknown_168[0x18];
    int start_trigger;           /* +0x180 trigger set to 1 when started in mode 1 (verified) */
    char unknown_184[0x08];
    int mode;                    /* +0x18c 1 set a trigger, 2 struggle, 3 bars (verified use in scene_mgr_start) */
    int decl_a;                  /* +0x190 declaration index of actor a (verified) */
    int decl_b;                  /* +0x194 of actor b (verified) */
    int decl_c;                  /* +0x198 of actor c (verified) */
    int message_value;           /* +0x19c sent as word 3 of message 0x47 (verified) */
    char unknown_1a0[0x10];
    int bar_range;               /* +0x1b0 bar random value is rand() % (this - 10) (verified use; role inferred) */
    char unknown_1b4[0x20];
    int bar_value;               /* +0x1d4 copied to every bar's second word (verified use) */
    char unknown_1d8[0x1c];
    unsigned int bar_count;      /* +0x1f4 number of bars (verified) */
    char unknown_1f8[0x04];
    Actor *actor_a;              /* +0x1fc (verified) */
    Actor *actor_b;              /* +0x200 0 when the same as a (verified) */
    Actor *actor_c;              /* +0x204 0 when the same as a (verified) */
    int unknown_208;             /* +0x208 cleared at start (open) */
    int unknown_20c;             /* +0x20c cleared at start (open) */
    int unknown_210;             /* +0x210 cleared by bars_reset (open) */
    int bar_on[4];               /* +0x214 set to 1 per bar (open count: 4 assumed, only bar_count is read) */
    int bar_values[4];           /* +0x224 (open) */
    int bar_random[4];           /* +0x234 (open) */
    int bars_cleared;            /* +0x244 cleared by bars_reset (open) */
    int started;                 /* +0x248 set to 1 by scene_mgr_start (verified) */
} SceneMgr;

/* The struggle flag: set when the struggle clip is past half, cleared when it ends (verified use). */
extern int scene_struggle_flag AT(0x40f818);
/* The scene manager that started (verified: set by scene_mgr_start). */
extern SceneMgr *scene_mgr_current AT(0x40f810);

int actor_alive(Actor *actor);                     /* 0x1411e0: non-null, health above 0 and flag bit 0 clear */
void scene_mgr_instant_hook(void);                 /* 0x1411d8 */
void scene_mgr_bars_reset(SceneMgr *mgr);          /* 0x141338 */
void scene_mgr_struggle_step(SceneMgr *mgr, int a1);   /* 0x141208 */
void scene_mgr_start(SceneMgr *mgr);               /* 0x1413f8 */
int scene_mgr_message(Actor *actor, int a1, int message, void *data, void *data2);   /* 0x141a90 */
int actor_clip_frame(Actor *actor);                /* 0x192110 */
float anim_clip_length(AnimState *anim);           /* 0x19deb8 */
int actor_clip_done(Actor *actor);                 /* 0x1920e0 */
void trigger_set(int n, int value);                /* 0x193000 */
int actor_send_message(Actor *target, Actor *sender, int message, int data, void *reply);

#endif
