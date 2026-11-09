/* door_spawn_free 0x101948: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Free hook of the door-spawn entity: releases the tracked list of actors (data +0x54, actor +0x1bc) if one was
 * made by door_spawn_setup (verified: disassembly; a tail call of mem_free_tracked). */
#include "scriptent.h"
#include "save.h"

void door_spawn_free(Actor *actor)
{
    DoorSpawnData *d = DOOR_SPAWN(actor);

    if (d->list)
        mem_free_tracked(d->list);
}
