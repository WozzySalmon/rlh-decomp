/* shooting_range_update 0x130890: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the state
 * test wraps the body instead of returning early, which lets the last call become a sibling jump, and the named
 * step local gives the two timer subtractions the original's f0/f1/f2).
 * While running (state 1) counts both timers
 * down; each time the raise timer (+0x3c) runs out it raises a random target
 * (counting it in +0x40) and re-arms it with a random delay that shortens as
 * the total timer (+0x38) falls; when the total timer ends it sends itself
 * message 2 (stop). */
#include "gameplay.h"
#include "rand.h"

void shooting_range_update(Actor *actor)
{
    ShootingRangeData *d = SHOOTING_RANGE_DATA(actor);
    float t;

    if (ACTOR_STATE(actor) == 1) {
        float step = 0.033333335f;

        d->raise_timer = d->raise_timer - step;
        d->time_left = d->time_left - step;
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
            actor_send_message(actor, actor, MSG_STOP, 0, 0);
    }
}
