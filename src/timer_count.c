/* timer_count 0x104e60: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * One update of the running timer: counts down (not during a cinematic unless it asks to), and on zero fires and
 * restarts. */
#include "timer.h"
#include "system.h"
#include "camera_actor.h"


void timer_count(Actor *actor)
{
    TimerData *d = TIMER_DATA(actor);

    if (d->timer == 0) {
        timer_expire(actor);
        timer_restart(actor);
        return;
    }
    if (d->wait_cinematic == 0 && cinematic_mode_get() != 0)
        return;
    d->timer = d->timer - 1;
}
