/* examine_message 0x101a98: message 1 arms it, 2 disarms it, 0x29 fires it; 0x88 asks whether the id is one of its
 * three voice-over ids (reply 1); the rest are the shared script entity's. */
#include "container.h"

int examine_message(Actor *actor, Actor *sender, int message, int *data, int *reply)
{
    ExamineData *d = EXAMINE_DATA(actor);
    int id;

    if (message == 2) {
        d->armed = 0;
        return 1;
    }
    if (message == 1) {
        d->armed = message;
        return 1;
    }
    if (message == 0x29) {
        examine_fire(actor);
        return 1;
    }
    if (message == 0x88) {
        id = data[0];
        if (d->voice[0] == id || d->voice[1] == id || d->voice[2] == id)
            *reply = 1;
        return 1;
    }
    return scriptent_use_message(actor, (int)sender, message, data, reply);
}
