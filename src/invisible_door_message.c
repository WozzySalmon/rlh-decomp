/* invisible_door_message 0x12dcb0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the two
 * messages are a switch of two cases that break, with the default returning 0 and one return 1 after it, and the
 * state is the InvisibleDoorData member at +0x20 (not a folded +0x188 cast)).
 * Message 0x47 from a sender whose message
 * is 0x23 sets the door's state (+0x188) to 2; message 0x59 sets it to the
 * supplied value (inferred). Returns 1 for those, else 0. */
#include "door.h"

int invisible_door_message(Actor *actor, int sender, int message, int *data)
{
    InvisibleDoorData *d = INVISIBLE_DOOR_DATA(actor);

    switch (message) {
    case MSG_CHANGE_STATE:
        if (data[3] == 0x23)
            d->state = 2;
        break;
    case 0x59:
        d->state = data[0];
        break;
    default:
        return 0;
    }
    return 1;
}
