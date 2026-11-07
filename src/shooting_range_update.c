/* shooting_range_update 0x130890: while running (state 1) counts both timers
 * down; each time the raise timer (+0x3c) runs out it raises a random target
 * (counting it in +0x40) and re-arms it with a random delay that shortens as
 * the total timer (+0x38) falls; when the total timer ends it sends itself
 * message 2 (stop). */
#include "gameplay.h"
#include "rand.h"

typedef struct RangeData {
    char unknown_00[0x14];
    float duration;              /* +0x14 total seconds (inferred) */
    float delay_start_min;       /* +0x18 raise delay range at the start (inferred) */
    float delay_start_max;       /* +0x1c (inferred) */
    float delay_end_min;         /* +0x20 ... and at the end (inferred) */
    float delay_end_max;         /* +0x24 (inferred) */
    float pass_ratio;            /* +0x28 hit ratio that earns the reward (inferred) */
    char unknown_2c[0x0c];
    float time_left;             /* +0x38 (inferred) */
    float raise_timer;           /* +0x3c (inferred) */
    int raised;                  /* +0x40 targets raised (inferred) */
    int hits;                    /* +0x44 targets hit (inferred) */
} RangeData;

void shooting_range_update(Actor *actor)
{
    RangeData *d = (RangeData *)((char *)actor + 0x168);
    float t;

    if (ACTOR_STATE(actor) != 1)
        return;
    d->raise_timer = d->raise_timer - 0.033333335f;
    d->time_left = d->time_left - 0.033333335f;
    if (d->raise_timer <= 0.0f) {
        do {
            if (range_raise_random(actor))
                d->raised = d->raised + 1;
            t = d->time_left / d->duration;
            d->raise_timer = d->raise_timer +
                rand_float_range(d->delay_start_min + t * (d->delay_end_min - d->delay_start_min),
                                 d->delay_start_max + t * (d->delay_end_max - d->delay_start_max));
        } while (d->raise_timer <= 0.0f);
    }
    if (d->time_left <= 0.0f)
        actor_send_message(actor, actor, 2, 0, 0);
}
