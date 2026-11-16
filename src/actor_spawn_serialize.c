/* actor_spawn_serialize 0x104160: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the count
 * reached two ways: the call's argument built straight from actor, the store through a spawn-data pointer, so the
 * base is actor+0x168 and the field at +0x84, as the original).
 * Saves or loads the spawn count; on load in level 0xd it is cleared. */
#include "spawner.h"
#include "screen.h"

int actor_spawn_serialize(Actor *actor, int mode, char *buffer)
{
    char *start = buffer;
    /* The original reaches the field two ways: the call's argument is the count's address
     * built from actor (actor + 0x1ec, inferred from the matching code), while the store
     * goes through a spawn-data pointer (actor + 0x168, field +0x84). */
    ActorSpawnData *data = ACTOR_SPAWN_DATA(actor);

    buffer += serialize_u32(&ACTOR_SPAWN_DATA(actor)->spawned, buffer, mode);
    if ((mode & 2) && game_state == 0xd)
        data->spawned = 0;
    return buffer - start;
}
