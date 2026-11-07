/* spawn_closest_serialize 0x104c50: saves or loads the spawn count. */
#include "spawner.h"

int spawn_closest_serialize(Actor *actor, int mode, char *buffer)
{
    return serialize_u32(&SPAWN_CLOSEST_DATA(actor)->spawned, buffer, mode);
}
