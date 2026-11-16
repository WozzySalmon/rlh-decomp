/* spawn_closest_serialize 0x104c50: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the
 * buffer pointer is advanced by the call's byte count and the function returns the distance from the start, as the
 * other serialize functions).
 * Saves or loads the spawn count. */
#include "spawner.h"

int spawn_closest_serialize(Actor *actor, int mode, char *buffer)
{
    char *start = buffer;

    buffer += serialize_u32(&SPAWN_CLOSEST_DATA(actor)->spawned, buffer, mode);
    return buffer - start;
}
