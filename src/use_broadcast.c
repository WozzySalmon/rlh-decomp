/* use_broadcast 0x18ffb8: sends `message` (no data, no reply) to the triggers and to every actor of the sixteen kinds that can be used; returns how many actors got it. */
#include "actor_update.h"

static const unsigned char use_kinds[] = {
    0x21, 0x25, 0x29, 0x24, 0x23, 0x28, 0x27, 0x2a,
    0x26, 0x2c, 0x2e, 0x2f, 0x3c, 0x3f, 0x40, 0x4c
};

int use_broadcast(Actor *source, int message)
{
    int count = 0, i;

    triggers_send(source, message, 0, 0);
    for (i = 0; i < 16; i++)
        count += send_to_kind(source, message, 0, use_kinds[i], 0);
    return count;
}
