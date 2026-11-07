/* spawn_closest_update 0x104b30: while its triggers allow and it may spawn, counts its timer down and spawns when it runs out; else when done, restarts its count. */
#include "spawner.h"

void spawn_closest_update(Actor *actor)
{
    SpawnClosestData *d = SPAWN_CLOSEST_DATA(actor);
    int done;

    if (actor->flags & 2)
        spawn_closest_setup(actor);
    if (trigger_get(d->trigger_a) && trigger_get(d->trigger_b) && !trigger_get(d->trigger_c)) {
        if (spawn_closest_may_spawn(actor)) {
            if (d->timer <= 0.0f) {
                spawn_closest_spawn(actor);
                d->timer = d->period;
            } else {
                d->timer = d->timer - 0.033333335f;
            }
        }
    } else {
        actor_send_message(actor, actor, 0x72, (int)&done, 0);
        if (done && d->max_spawns != 0)
            d->spawned = 0;
    }
}
