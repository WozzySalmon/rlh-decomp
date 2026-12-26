/* spawn_closest_serialize 0x104c50: Saves or loads the spawn count.
 * Written this way to match: the buffer pointer is advanced by the call's byte count and the function returns the
 * distance from the start, as the other serialize functions. */
#include "spawner.h"

int spawn_closest_serialize(Actor *actor, int mode, char *buffer)
{
    char *start = buffer;

    buffer += serialize_u32(&SPAWN_CLOSEST_DATA(actor)->spawned, buffer, mode);
    return buffer - start;
}
