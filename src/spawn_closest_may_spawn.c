/* spawn_closest_may_spawn 0x1041d8: 0 while its last spawn is still alive, else whether it is under its spawn limit. */
#include "spawner.h"

int spawn_closest_may_spawn(Actor *actor)
{
    SpawnClosestData *d = SPAWN_CLOSEST_DATA(actor);

    if (d->last && SPAWN_KIND(d->last) == d->kind && SPAWN_HEALTH(d->last) > 0)
        return 0;
    if (d->max_spawns <= 0)
        return 1;
    return d->max_spawns >= d->spawned;
}
