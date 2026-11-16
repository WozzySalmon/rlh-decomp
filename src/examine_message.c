/* examine_message 0x101a98: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the message handler
 * is a switch of the four cases, each breaking to one return 1 after it, which gives the original's compare tree
 * and its single shared return block).
 * Message 1 arms it, 2 disarms it, 0x29 fires it; 0x88 asks whether the id is one of its
 * three voice-over ids (reply 1); the rest are the shared script entity's. */
#include "container.h"

int examine_message(Actor *actor, Actor *sender, int message, int *data, int *reply)
{
    ExamineData *d = EXAMINE_DATA(actor);

    /* A switch, not a chain of ifs: every case breaks and one `return 1` follows the switch, which is what the
     * original's compare tree, body order and single shared return block come from (the 0x29 body sets v0 itself). */
    switch (message) {
    case 0x29:
        examine_fire(actor);
        break;
    case MSG_START:
        d->armed = message;
        break;
    case 0x88: {
        int id = data[0];

        if (d->voice[0] == id || d->voice[1] == id || d->voice[2] == id)
            *reply = 1;
        break;
    }
    case MSG_STOP:
        d->armed = 0;
        break;
    default:
        return scriptent_use_message(actor, (int)sender, message, data, reply);
    }
    return 1;
}
