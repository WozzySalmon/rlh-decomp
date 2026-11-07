/* holo_target_update 0x130528: a holo target's states: 0 hidden (body bit 31
 * kept set), 1 rising (when the clip is done: state 2, the hit count and
 * timer loaded, bit 31 cleared), 2 up (the timer runs out: lowered), 3
 * lowered (when its clip is done: state 0). */
#include "gameplay.h"

typedef struct HoloData {
    char unknown_00[0x14];
    int hits;                    /* +0x14 hits to lower it (inferred) */
    float time;                  /* +0x18 seconds it stays up (inferred) */
    char unknown_1c[0x10];
    int hits_left;               /* +0x2c (inferred) */
    float timer;                 /* +0x30 (inferred) */
} HoloData;

void holo_target_lower(Actor *actor, int hit);

void holo_target_update(Actor *actor)
{
    HoloData *d = (HoloData *)((char *)actor + 0x168);
    unsigned int *body_word;

    switch (ACTOR_STATE(actor)) {
    case 0:
        *(unsigned int *)((char *)ACTOR_BODY(actor) + 0x154) |= 0x80000000;
        break;
    case 1:
        if (actor_clip_done(actor)) {
            ACTOR_STATE(actor) = 2;
            d->timer = d->time;
            d->hits_left = d->hits;
            body_word = (unsigned int *)((char *)ACTOR_BODY(actor) + 0x154);
            *body_word &= 0x7fffffff;
        }
        break;
    case 2:
        d->timer = d->timer - 0.033333335f;
        if (d->timer < 0.0f)
            holo_target_lower(actor, 0);
        break;
    case 3:
        if (actor_clip_done(actor))
            ACTOR_STATE(actor) = 0;
        break;
    }
}
