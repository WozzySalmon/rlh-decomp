/* timer_on_trigger 0x104ee0: message 0x29: a running timer counts; a finished one clears its two triggers; an idle one starts. */
#include "timer.h"

void timer_on_trigger(Actor *actor)
{
    TimerData *d = TIMER_DATA(actor);

    if ((unsigned int)(d->state - 1) < 2) {
        timer_count(actor);
        return;
    }
    if (d->state == TIMER_DONE) {
        trigger_set(d->trigger_a, 0);
        trigger_set(d->trigger_b, 0);
        return;
    }
    d->count_left = d->repeat_count;
    d->state = d->repeat_count ? TIMER_COUNTED : TIMER_FOREVER;
    timer_restart(actor);
    timer_count(actor);
}
