/* spawn_closest_free 0x104c30: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Free hook of the spawn-closest entity: releases the list at +0x1b0 (SpawnClosestData.list) if there is one; a tail
 * call of mem_free_tracked (verified: disassembly). */
#include "spawner.h"

void spawn_closest_free(Actor *actor)
{
    if (SPAWN_CLOSEST_DATA(actor)->list)
        mem_free_tracked(SPAWN_CLOSEST_DATA(actor)->list);
}
