/* actor_spawn_message 0x103cb0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the 0x72
 * and 0x78 arms share one `*data` store after their tests, the loop tests are `((flags ^ 1) & 1)`, and one extra
 * use of the data pointer puts it in s1).
 * Messages: 0x29 runs a spawn and answers its result; 0x12 releases the spawned actors (the controlled one and
 * every one it made that is not hidden); 0x72 asks "is it idle"; 0x78 asks whether the sender is its target; 1
 * copies a spawn; others reach the spawned actors while it is busy, then the common handler. */
#include "spawner.h"

int actor_spawn_message(Actor *actor, Actor *sender, int message, int *data, int *reply)
{
    ActorSpawnData *d = ACTOR_SPAWN_DATA(actor);
    Actor *a;
    int i;

    if (message == 0x29) {
        int r = spawn_tick(actor);
        /* nudge: the extra use of `data` makes the allocator give it s1, as in the original; the
           empty asm writes no instruction. */
        __asm__ __volatile__ ("" : : "r" (data));
        if (data)
            *data = r;
        return 1;
    }
    if (message == MSG_DELETE) {
        if (d->target_decl && actor_by_decl_index(d->target_decl) && data)
            actor_send_message(actor_by_decl_index(d->target_decl), actor, 0x79, 0, 0);
        if (d->last_spawn && d->last_spawn == controlled_actor) {
            actor_send_message(d->last_spawn, sender, MSG_DELETE, 0, 0);
            d->last_spawn = 0;
        } else {
            for (i = 0; i < *actor_list_count; i++) {
                a = actor_list_at(&actor_list_pool, i);
                if (SPAWNED_BY(a) == actor && ((a->flags ^ 1) & 1))
                    actor_send_message(a, sender, MSG_DELETE, 0, 0);
            }
        }
        if (!data)
            return 1;
    } else if (message == MSG_QUERY_STATE) {
        if (!(d->limit_count > 0 && d->spawned < d->limit_count) && !d->busy) {
            *data = 1;
            return 1;
        }
        *data = 0;
        return 1;
    } else if (message == 0x78) {
        if (actor_by_decl_index(d->target_decl) == sender)
            *data = 1;
        else
            *data = 0;
        return 1;
    } else if (message == MSG_START) {
        *reply = spawn_copy(actor, (int)data);
    } else if (d->busy) {
        for (i = 0; i < *actor_list_count; i++) {
            a = actor_list_at(&actor_list_pool, i);
            if (SPAWNED_BY(a) == actor && SPAWN_HEALTH(a) > 0 && ((a->flags ^ 1) & 1)) {
                actor_send_message(a, sender, message, (int)data, reply);
                return 1;
            }
        }
    }
    return scriptent_use_message(actor, (int)sender, message, data, reply);
}
