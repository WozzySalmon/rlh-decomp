/* actor_spawn_update 0x103f50: first time through, hides the actors it will spawn from and clears their state; then spawns while its triggers allow, else (once idle) restarts its count; then the common update. */
#include "spawner.h"

void actor_spawn_update(Actor *actor)
{
    ActorSpawnData *d = ACTOR_SPAWN_DATA(actor);
    int idle, i;
    Actor *a;

    if (d->initialised == 0) {
        for (i = 0; i < 4; i++) {
            if (d->pending[i] == -1)
                continue;
            a = actor_by_decl_index(d->pending[i]);
            if (a) {
                *(int *)((char *)a + 0x104) = 0;   /* open */
                *(int *)((char *)a + 0x100) = 0;   /* open */
                a->flags |= ACTOR_HIDE_FLAGS | 0x1000000;   /* 0x1000000: open */
                actor_change_model(a, 0);
            } else {
                d->pending[i] = -1;
            }
        }
        d->initialised = 1;
    }
    if (trigger_get(d->trigger_a) && trigger_get(d->trigger_b) && !trigger_get(d->trigger_c)) {
        spawn_tick(actor);
    } else {
        actor_send_message(actor, actor, 0x72, (int)&idle, 0);
        if (idle && d->limit_count != 0)
            d->spawned = 0;
    }
    scriptent_update_common(actor);
}
