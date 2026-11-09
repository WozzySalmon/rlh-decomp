/* ambience_release 0x128a80: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Ends a room-wide ambience volume (radius 0, no target) that is on: resets the current ambience colour and intensity
 * to 0 and sets the room ambient back to the default (verified). ambience_set_current's second argument is the float
 * in f12 the original passes through unset (0.0 here). */
#include "light.h"

void ambience_release(Actor *actor)
{
    AmbienceData *d = (AmbienceData *)((char *)actor + 0x168);

    if (d->radius == 0.0f && d->target == -1 && d->on) {
        ambience_set_current(0, 0.0f);
        set_room_ambient(&default_room_ambient);
    }
}
