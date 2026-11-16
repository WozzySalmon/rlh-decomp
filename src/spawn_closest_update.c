/* spawn_closest_update 0x104b30: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the
 * message call drops its result through a void type, which frees v0 for the reply word the original loads there).
 * While its triggers allow and it may spawn, counts its timer down and spawns when it runs out; else when done,
 * restarts its count. */
#include "spawner.h"

/* The original drops the message's result: called through a void type, which the build needs for the same
 * register choice (verified: with the int result the reply word is loaded into v1, where the original has v0). */
#define send_message_dropped ((void (*)(Actor *, Actor *, int, int, void *))actor_send_message)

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
        send_message_dropped(actor, actor, MSG_QUERY_STATE, (int)&done, 0);
        if (done && d->max_spawns != 0)
            d->spawned = 0;
    }
}
