/* timer_update 0x105000: Goes idle unless its first two triggers are set and its third is clear, then the common
 * scripted-entity update. */
#include "timer.h"
#include "scriptent.h"

void timer_update(Actor *actor)
{
    TimerData *d = TIMER_DATA(actor);

    if (!trigger_get(d->trigger_a))
        d->state = TIMER_IDLE;
    else if (!trigger_get(d->trigger_b))
        d->state = TIMER_IDLE;
    else if (trigger_get(d->trigger_c))
        d->state = TIMER_IDLE;
    scriptent_update_common(actor);
}
