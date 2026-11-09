/* door_change_state 0x12aa00: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Message 0x47 from a sender whose word 3 is 0x23 clears the door's first trigger word and requests the open state
 * (verified). */
#include "door.h"

void door_change_state(Actor *actor, int *data)
{
    DoorData *d = DOOR_DATA(actor);

    if (data[3] == 0x23) {
        d->flag_a = 0;
        d->requested = DOOR_OPEN;
    }
}
