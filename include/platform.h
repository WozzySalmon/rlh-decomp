/* platform.h: the moving platforms (lifts and turntables) and their
 * summoner stops. The data blocks start at actor +0x168; offsets from the
 * disassembly (verified) unless marked; roles from the port's
 * world-rules.md (the "words" are script words). */
#ifndef PLATFORM_H
#define PLATFORM_H
#include "rlh.h"
#include "actor.h"

typedef struct PlatformData {
    char unknown_00[0x14];
    float speed;                 /* +0x14 (actor +0x17c) travel speed, per second (verified use: platform_update) */
    int travel_sound;            /* +0x18 (actor +0x180) sound played when it sets off (verified use) */
    char unknown_1c[0x04];
    int sound_handle;            /* +0x20 (actor +0x188) handle of that sound (verified) */
    int first_stop;              /* +0x24 (actor +0x18c) declaration index of the first stop, -1 none (verified: platform_can_go_back) */
    float reach;                 /* +0x28 (actor +0x190) how far a rider's use reaches the panel (word 10; verified use) */
    int turntable;               /* +0x2c (actor +0x194) nonzero: it turns in place instead of travelling (verified use: platform_update) */
    char unknown_30[0x08];
    int trigger_flag;            /* +0x38 (actor +0x1a0) trigger flag that raises it / lowers it when clear (verified use) */
    int done_flag;               /* +0x3c (actor +0x1a4) trigger flag set when raised, cleared when lowered (verified use) */
    int state;                   /* +0x40 (actor +0x1a8) 0 down, 1 raising, 2 up, 4 lowering (verified use) */
    char unknown_44[0x08];
    int moving;                  /* +0x4c (actor +0x1b4) nonzero while it travels between stops (inferred) */
    Actor *previous_stop;        /* +0x50 (actor +0x1b8) (the port's notes; open here) */
    Actor *target_stop;          /* +0x54 (actor +0x1bc) the stop it is heading to, 0 none (verified use) */
    Actor *current_stop;         /* +0x58 (actor +0x1c0) the stop it is at (verified use) */
    float rate;                  /* +0x5c (actor +0x1c4) the most it moves or turns per update (verified use) */
    float remaining;             /* +0x60 (actor +0x1c8) distance left on the segment, or the turntable's angle in degrees (verified use) */
    float target_angle;          /* +0x64 (actor +0x1cc) the turntable's angle to reach (verified use) */
    int enabled;                 /* +0x68 (actor +0x1d0) 0 until a first message 1 enables it (verified) */
} PlatformData;
#define PLATFORM(a) ((PlatformData *)((char *)(a) + 0x168))

typedef struct PlatformSummonerData {
    char unknown_00[0x14];
    int next_link;               /* +0x14 (actor +0x17c) the next stop's link; negative at the end (verified use: platform_can_go_back) */
    char unknown_18[0x04];
    float use_reach;             /* +0x1c (actor +0x184) distance a user can summon from (word 7; verified use) */
    char unknown_20[0x08];
    int call_flag;               /* +0x28 (actor +0x190) trigger flag that calls the platform (word 10; verified use) */
    int here_flag;               /* +0x2c (actor +0x194) trigger flag set while the platform is here (word 11; verified use) */
    int enabled;                 /* +0x30 (actor +0x198) (verified) */
    Actor *platform;             /* +0x34 (actor +0x19c) the platform that owns this stop (verified) */
} PlatformSummonerData;
#define PLATFORM_SUMMONER(a) ((PlatformSummonerData *)((char *)(a) + 0x168))

int platform_panel_position(Actor *platform, RwV3d *out);                       /* 0x1cd1b8 */
int platform_in_reach(RwV3d *point, Actor *actor, int cone, float reach);       /* 0x1cd240 */
int platform_can_go_back(Actor *platform, int flag);                            /* 0x1cd6a0 */
int platform_message(Actor *actor, Actor *sender, int message, int data, void *reply);   /* 0x1cf038 */
void platform_summoner_update(Actor *actor);                                    /* 0x1cf3b8 */
int platform_summoner_message(Actor *actor, Actor *sender, int message, int data, void *reply);   /* 0x1cf428 */
void platform_route_to(Actor *target, Actor *platform);                         /* 0x1cd460 */
void platform_step_stop(Actor *platform, int back);                             /* 0x1cd558 */
void platform_start_segment(Actor *platform, Actor *target);                    /* 0x1cdb80 */
void platform_update(Actor *actor);                                             /* 0x1ce150 */
void platform_setup(Actor *actor) AT(0x1cd7e0);
void platform_stop_position(RwV3d *out, Actor *stop) AT(0x1cda48);
void platform_raise(Actor *actor) AT(0x1ce030);
void platform_lower(Actor *actor) AT(0x1ce0c0);
extern float platform_rider_lift AT(0x410608);       /* added to a standing player's height by platform_update (verified use; value open) */

void *anim_find_frame_by_id(AnimState *anim, int id);                           /* 0x19cf88 */
void frame_world_position(void *frame, RwV3d *out);                             /* 0x1cfcb0 */
RwV3d *actor_target_position(void *attach);                                     /* 0x1929b8 */
int actor_point_in_facing_cone(Actor *actor, RwV3d *point, int a2, float cone); /* 0x1968c0 */
int actor_play_sound(int sound, Actor *actor, int a2, int a3, float f12, float f13);   /* 0x195028 */
int actor_send_message(Actor *target, Actor *sender, int message, int data, void *reply);   /* 0x18fc40 */
void actor_delete(Actor *actor);                                                /* 0x18bdc8 */
Actor *actor_by_decl_index(int index);                                          /* 0x18df48 */
int trigger_get(int n);                                                         /* 0x192fd0 */
void trigger_set(int n, int value);                                             /* 0x193000 */

#endif
