/* use_broadcast 0x18ffb8: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the loop over the
 * kinds table is written out as sixteen calls (the original is unrolled)).
 * Sends `message` (no data, no reply) to the triggers and to every actor of the sixteen kinds that can be used;
 * returns how many actors got it. */
#include "actor_update.h"

int use_broadcast(Actor *source, int message)
{
    int count;

    triggers_send(source, message, 0, 0);
    count = send_to_kind(source, message, 0, 0x21, 0);
    count += send_to_kind(source, message, 0, 0x25, 0);
    count += send_to_kind(source, message, 0, 0x29, 0);
    count += send_to_kind(source, message, 0, 0x24, 0);
    count += send_to_kind(source, message, 0, 0x23, 0);
    count += send_to_kind(source, message, 0, 0x28, 0);
    count += send_to_kind(source, message, 0, 0x27, 0);
    count += send_to_kind(source, message, 0, 0x2a, 0);
    count += send_to_kind(source, message, 0, 0x26, 0);
    count += send_to_kind(source, message, 0, 0x2c, 0);
    count += send_to_kind(source, message, 0, 0x2e, 0);
    count += send_to_kind(source, message, 0, 0x2f, 0);
    count += send_to_kind(source, message, 0, 0x3c, 0);
    count += send_to_kind(source, message, 0, 0x3f, 0);
    count += send_to_kind(source, message, 0, 0x40, 0);
    count += send_to_kind(source, message, 0, 0x4c, 0);
    return count;
}
