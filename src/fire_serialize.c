/* fire_serialize 0x1b0f58: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Saves / loads a fire's flags and three timers
 * (+0x1b8, +0x1b4, +0x1c0, +0x1bc); returns the bytes used. */
#include "fire.h"

int fire_serialize(Actor *actor, int mode, char *buffer)
{
    char *start = buffer;

    buffer += serialize_u32(&FIRE_FLAGS(actor), buffer, mode);
    buffer += save_word(&FIRE_TIMER(actor), buffer, mode);
    buffer += save_word(&FIRE_BURN_TIME(actor), buffer, mode);
    buffer += save_word(&FIRE_RAMP(actor), buffer, mode);
    return buffer - start;
}
