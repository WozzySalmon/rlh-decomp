/* actor_spawn_serialize 0x104160: saves or loads the spawn count; on load in level 0xd it is cleared. */
#include "spawner.h"
#include "screen.h"

int actor_spawn_serialize(Actor *actor, int mode, char *buffer)
{
    char *start = buffer;

    buffer += serialize_u32(&ACTOR_SPAWN_DATA(actor)->spawned, buffer, mode);
    if ((mode & 2) && game_state == 0xd)
        ACTOR_SPAWN_DATA(actor)->spawned = 0;
    return buffer - start;
}
