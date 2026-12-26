/* actor_spawn_free 0x104140: Free hook of the actor-spawn entity: releases its slot table (SpawnerData.slots, actor
 * +0x1f0) if one was allocated; a tail call of mem_free_tracked (verified: disassembly). */
#include "spawner.h"

void actor_spawn_free(Actor *actor)
{
    if (SPAWNER(actor)->slots)
        mem_free_tracked(SPAWNER(actor)->slots);
}
