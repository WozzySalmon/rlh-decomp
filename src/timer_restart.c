/* timer_restart 0x104e18: reloads the timer's period; a counted timer uses up one repeat, or finishes when none is left. */
#include "timer.h"

void timer_restart(Actor *actor)
{
    TimerData *d = TIMER_DATA(actor);

    if (d->state == TIMER_COUNTED) {
        if (d->count_left == 0) {
            d->state = TIMER_DONE;
            return;
        }
        d->count_left = d->count_left - 1;
    }
    d->timer = d->duration;
}
