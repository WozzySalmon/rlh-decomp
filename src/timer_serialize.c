/* timer_serialize 0x105070: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Saves or loads the timer's repeats left, countdown and state. */
#include "timer.h"

int timer_serialize(Actor *actor, int mode, char *buffer)
{
    char *start = buffer;
    TimerData *d = TIMER_DATA(actor);

    buffer += serialize_u32(&d->count_left, buffer, mode);
    buffer += serialize_u32(&d->timer, buffer, mode);
    buffer += serialize_u32(&d->state, buffer, mode);
    return buffer - start;
}
