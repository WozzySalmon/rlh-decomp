/* ambience_update 0x1286d0: an ambience volume switches itself on or off
 * (messages 1 and 2) as its two triggers change. */
#include "light.h"

void ambience_update(Actor *actor)
{
    AmbienceData *d = (AmbienceData *)((char *)actor + 0x168);
    int should_be_on = 0;

    if (trigger_get(d->flag_a))
        should_be_on = trigger_get(d->flag_b) != 0;
    if (should_be_on) {
        if (!d->on)
            actor_send_message(actor, actor, 1, 0, 0);
    } else if (d->on) {
        actor_send_message(actor, actor, 2, 0, 0);
    }
}
