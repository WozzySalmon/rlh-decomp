/* timer_restart 0x104e18: Reloads the timer's period; a counted timer uses up one repeat, or finishes when none is
 * left.
 * Written this way to match: the counted branch keeps its own timer reload instead of sharing the tail. */
#include "timer.h"

void timer_restart(Actor *actor)
{
    TimerData *d = TIMER_DATA(actor);

    if (d->state == TIMER_COUNTED) {
        if (d->count_left != 0) {
            d->count_left = d->count_left - 1;
            d->timer = d->duration;
        } else {
            d->state = TIMER_DONE;
        }
        return;
    }
    d->timer = d->duration;
}
