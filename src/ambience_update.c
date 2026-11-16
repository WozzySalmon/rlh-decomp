/* ambience_update 0x1286d0: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the change
 * decomp-permuter found (2026-11-13; research/permuter/tries/ambience_update.c)).
 * An ambience volume switches itself on or off
 * (messages 1 and 2) as its two triggers change. */
#include "light.h"

void ambience_update(Actor *actor)
{
    AmbienceData *d = (AmbienceData *)(ACTOR_DATA(actor));
    int should_be_on = 0;

    if (trigger_get(d->flag_a))
        should_be_on = trigger_get(d->flag_b) != 0;
    if (should_be_on) {
        if (!d->on) {
            actor_send_message(actor, actor, MSG_START, 0, 0);
            /* nudge: no effect (the compiler drops both); without it this message is sent as a tail call, which
             * the original's isn't */
            d->on++;
            d->on--;
        }
    } else if (d->on) {
        actor_send_message(actor, actor, MSG_STOP, 0, 0);
    }
}
