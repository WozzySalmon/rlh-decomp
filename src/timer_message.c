/* timer_message 0x104f88: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Message 0x29 runs the timer's trigger action; 0x88 asks whether the id is one of its three voice-over ids
 * (always answers 1 as handled); the rest go to the common handler. */
#include "timer.h"

int timer_message(Actor *actor, int a1, int message, int *data, int *reply)
{
    TimerData *d = TIMER_DATA(actor);
    int id;

    if (message == 0x29) {
        timer_on_trigger(actor);
        return 1;
    }
    if (message == 0x88) {
        id = data[0];
        if (d->voice_over[0] == id || d->voice_over[1] == id || d->voice_over[2] == id)
            *reply = 1;
        return 1;
    }
    return scriptent_use_message(actor, a1, message, data, reply);
}
