/* spawn_closest2_serialize 0x17ca60: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since it
 * returns buffer - start, the bytes used, as the original does).
 * Saves or loads the zone's word 1 (actor +0x16c). */
#include "effect.h"
#include "save.h"

int spawn_closest2_serialize(Actor *actor, int mode, char *buffer)
{
    char *start = buffer;

    buffer += serialize_u32(&EFFECT_ZONE_DATA(actor)->section, buffer, mode);
    return buffer - start;
}
