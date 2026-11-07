/* timer.h: the timer entity (src/timer_*): a scripted entity whose data
 * block starts at actor +0x168. Offsets are from the disassembly
 * (verified); the roles are inferred from how they are used. */
#ifndef TIMER_H
#define TIMER_H
#include "rlh.h"
#include "actor.h"
#include "gameplay.h"

#define TIMER_IDLE    0   /* inferred */
#define TIMER_COUNTED 1   /* running, with a repeat count (inferred) */
#define TIMER_FOREVER 2   /* running, no repeat count (inferred) */
#define TIMER_DONE    3   /* finished: clears its two triggers on the next fire (inferred) */

typedef struct TimerData {
    char unknown_00[0x14];
    int trigger_a;               /* +0x14 must be set or the timer goes idle (verified: timer_update) */
    int trigger_b;               /* +0x18 likewise; also cleared when finished (verified) */
    char unknown_1c[0x04];
    int trigger_c;               /* +0x20 must be clear (verified: timer_update) */
    char unknown_24[0x14];
    int trigger_out;             /* +0x38 set when the timer fires (verified: timer_expire) */
    int movie;                   /* +0x3c index in the movie name list; 0 none (inferred) */
    char unknown_40[0x04];
    int actor_decl;              /* +0x44 declaration index of the actor the sound plays on (inferred) */
    int voice_over[3];           /* +0x48 voice-over ids, one picked at random; also the ids message 0x88 answers (verified) */
    int sound[3];                /* +0x54 sound ids, one picked at random (verified) */
    int duration;                /* +0x60 updates per period (inferred) */
    int repeat_count;            /* +0x64 repeats; 0 forever (inferred) */
    int rumble;                  /* +0x68 rumble strength; 0 none (inferred) */
    float rumble_seconds;        /* +0x6c (inferred) */
    float rumble_arg;            /* +0x70 (inferred) */
    int wait_cinematic;          /* +0x74 nonzero: counts down even in a cinematic (inferred) */
    int count_left;              /* +0x78 repeats left (verified: serialized) */
    int timer;                   /* +0x7c updates left (verified: serialized) */
    int state;                   /* +0x80 TIMER_* (verified: serialized) */
} TimerData;

#define TIMER_DATA(actor) ((TimerData *)((char *)(actor) + 0x168))

extern const char *movie_names[] AT(0x2dbb48);   /* filled at run time (zero in the file; inferred) */
int file_exists(const char *name);                     /* 0x157a10 */
void voice_over_play(int id, int a1, int a2);          /* 0x155b70: args inferred */
void movie_finish_trigger(int trigger);                /* 0x170980: args inferred */
int trigger_get(int n);
void trigger_set(int n, int value);
void scriptent_update_common(Actor *actor);            /* 0x102748 */

void timer_expire(Actor *actor);                       /* 0x104c98 */
void timer_restart(Actor *actor);                      /* 0x104e18 */
void timer_count(Actor *actor);                        /* 0x104e60 */
void timer_on_trigger(Actor *actor);                   /* 0x104ee0 */

#endif
