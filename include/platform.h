/* platform.h: the moving platforms (lifts and turntables) and their
 * summoner stops. The data blocks start at actor +0x168; offsets from the
 * disassembly (verified) unless marked; roles from the port's
 * world-rules.md (the "words" are script words). */
#ifndef PLATFORM_H
#define PLATFORM_H
#include "rlh.h"
#include "gameplay.h"
#include "actor.h"
#include "cone.h"

typedef struct PlatformData {
    int model;                   /* +0x00 (actor +0x168) the model group (word 0), handed to actor_change_model by platform_init (verified: world-rules.md) */
    int section;                 /* +0x04 (actor +0x16c) the actor's world section: actor_set_body_position re-finds it there; platform_setup keeps it across its body move (verified use) */
    char unknown_08[0x0c];       /* +0x08 words 2 to 4 (draw flags, type, spawner in the common block head); nothing
                                  * reads them through this view (verified: no use) */
    float speed;                 /* +0x14 (actor +0x17c) travel speed, per second (verified use: platform_update) */
    int travel_sound;            /* +0x18 (actor +0x180) sound played when it sets off (verified use) */
    char unknown_1c[0x04];       /* +0x1c word 7: nothing reads it (verified: no use) */
    int sound_handle;            /* +0x20 (actor +0x188) handle of that sound (verified) */
    int first_stop;              /* +0x24 (actor +0x18c) declaration index of the first stop, -1 none (verified: platform_can_go_back) */
    float reach;                 /* +0x28 (actor +0x190) how far a rider's use reaches the panel (word 10; verified use) */
    int turntable;               /* +0x2c (actor +0x194) nonzero: it turns in place instead of travelling (verified use: platform_update) */
    float margin_x;              /* +0x30 (actor +0x198, word 12) margin kept from the footprint's sides, passed on by platform_contact (inferred) */
    float margin_z;              /* +0x34 (actor +0x19c, word 13) margin kept at the ends (inferred) */
    int trigger_flag;            /* +0x38 (actor +0x1a0) trigger flag that raises it / lowers it when clear (verified use) */
    int done_flag;               /* +0x3c (actor +0x1a4) trigger flag set when raised, cleared when lowered (verified use) */
    int state;                   /* +0x40 (actor +0x1a8) 0 down, 1 raising, 2 up, 4 lowering (verified use) */
    int raise_sound;             /* +0x44 (actor +0x1ac, word 17) the sound platform_raise starts, a sound id as travel_sound is (verified: world-rules.md) */
    int lower_sound;             /* +0x48 (actor +0x1b0, word 18) the sound platform_lower starts (verified: world-rules.md) */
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
    int model;                   /* +0x00 (actor +0x168) the model group, word 0: platform_summoner_init gives it actor_change_model (verified use) */
    char unknown_04[0x10];       /* +0x04 words 1 to 4 of the common block head; nothing reads them through this view
                                  * (verified: no use) */
    int next_link;               /* +0x14 (actor +0x17c) the next stop's link; negative at the end (verified use: platform_can_go_back) */
    int path_point;              /* +0x18 (actor +0x180) index of the stop's path point, negative none (verified: platform_stop_position) */
    float use_reach;             /* +0x1c (actor +0x184) distance a user can summon from (word 7; verified use) */
    char unknown_20[0x08];       /* +0x20 words 8 and 9: nothing reads them (verified: no use) */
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
void platform_setup(Actor *actor);
RwV3d *platform_stop_position(RwV3d *out, Actor *stop);   /* 0x1cda48: the stop's path point position, else its own position, copied to out (returns out; verified) */
void platform_stop_point(Actor *stop, RwV3d *out);   /* 0x1cd758: the stop's path point, else its attached actor's position, else its own, copied to out */
RwV3d *platform_stop_facing(RwV3d *out, Actor *stop);                   /* 0x1cdae0: the stop's forward axis (the path point's attached actor's, else its own), copied to out; returns out (verified) */
void platform_contact(Actor *platform, Actor *rider);                   /* 0x1ceda8: a rider test and carry (verified) */
int platform_serialize(Actor *actor, int mode, char *buffer);           /* 0x1cf270 */
int platform_summoner_serialize(Actor *actor, int mode, char *buffer);  /* 0x1cf588 */
int platform_keep_inside(Actor *rider, void *frame, RwV3d *centre, RwV3d *size, int was_rider, RwV3d *out, float margin_x, float margin_z);   /* 0x1ce978 (args from platform_contact's one call; nonzero: *out is where to move the rider) */
void platform_init(Actor *actor);                                               /* 0x1cd718 */
void platform_summoner_init(Actor *actor);                                      /* 0x1cf378 */
void platform_raise(Actor *actor);
void platform_lower(Actor *actor);
extern float platform_rider_lift AT(0x410608);       /* added to a standing player's height by platform_update (verified use; value open) */


#endif
