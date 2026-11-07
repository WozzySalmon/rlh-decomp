/* spawn_closest_message 0x1049b8: 0x12 passes the message on to each listed actor and answers handled when mode is set; 0x72 asks "is it done spawning" (no spawns left, or its last one is dead); others go to the common handler. */
#include "spawner.h"

int spawn_closest_message(Actor *actor, int a1, int message, int *data, int *reply)
{
    SpawnClosestData *d = SPAWN_CLOSEST_DATA(actor);
    int i;

    if (message == 0x12) {
        for (i = 0; i < d->list_count; i++) {
            if (d->list[i])
                actor_send_message(d->list[i], actor, 0x12, d->mode ? 0 : 1, 0);
        }
        if (d->mode)
            return 1;
    } else if (message == 0x72) {
        if (d->max_spawns <= 0)
            *data = 0;
        else if (d->spawned < d->max_spawns)
            *data = 0;
        else if (d->last == 0)
            *data = 0;
        else if (SPAWN_KIND(d->last) == d->kind)
            *data = (SPAWN_HEALTH(d->last) == 0);
        else
            *data = 1;
        return 1;
    }
    return scriptent_use_message(actor, a1, message, data, reply);
}
