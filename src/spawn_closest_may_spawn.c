/* spawn_closest_may_spawn 0x1041d8: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the
 * result is a local set to 1 and overwritten when max_spawns > 0, returned once).
 * 0 while its last spawn is still alive, else whether it is under its spawn limit. */
#include "spawner.h"

int spawn_closest_may_spawn(Actor *actor)
{
    SpawnClosestData *d = SPAWN_CLOSEST_DATA(actor);
    int ok;

    if (d->last && SPAWN_KIND(d->last) == d->kind && SPAWN_HEALTH(d->last) > 0)
        return 0;
    ok = 1;
    if (d->max_spawns > 0)
        ok = d->max_spawns >= d->spawned;
    return ok;
}
