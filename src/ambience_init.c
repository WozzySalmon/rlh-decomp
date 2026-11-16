/* ambience_init 0x128630: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Starts an ambience volume: when both its triggers are set it sends itself message 1; a room-wide one (radius 0)
 * that is on then copies the default room ambient record (verified: disassembly). */
#include "light.h"

void ambience_init(Actor *actor)
{
    AmbienceData *d = (AmbienceData *)(ACTOR_DATA(actor));

    if (trigger_get(d->flag_a) && trigger_get(d->flag_b))
        actor_send_message(actor, actor, MSG_START, 0, 0);
    if (d->radius == 0.0f && d->on)
        ambience_copy_default(&default_room_ambient);
}
