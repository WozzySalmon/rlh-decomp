/* machinery_message 0x129bc0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Message 5 (verified): machine 0x53 sends the sender message 0x15 with the vector (12.1, 24, 10.1); returns 1 for
 * message 5, 0 for the others. */
#include "machinery.h"

int machinery_message(Actor *actor, Actor *sender, int message, int data, void *reply)
{
    MachineryData *d = MACHINERY_DATA(actor);

    if (message == 5) {
        if (d->type == 0x53) {
            RwV3d v;
            v.x = 12.1f;
            v.y = 24.0f;
            v.z = 10.1f;
            actor_send_message(sender, actor, 0x15, (int)&v, 0);
        }
        return 1;
    }
    return 0;
}
