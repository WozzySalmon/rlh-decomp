/* spawn_closest_message 0x1049b8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the two
 * message cases are one chain whose one, zero and common blocks are shared gotos (the compiler forks the shared
 * zero store into the branch delays), the last actor is read once into a local, and the 0x12 loop hoists d->list).
 * 0x12 passes the message on to each listed actor and answers handled when mode is set; 0x72 asks "is it done
 * spawning" (no spawns left, or its last one is dead); others go to the common handler. The one and zero blocks
 * are shared by the arms of each chain, so every arm jumps to them. */
#include "spawner.h"

int spawn_closest_message(Actor *actor, int a1, int message, int *data, int *reply)
{
    SpawnClosestData *d = SPAWN_CLOSEST_DATA(actor);
    Actor **list;
    int i;

    if (message == 0x12)
        goto do12;
    if (message != 0x72)
        goto common;
    {
        Actor *last = d->last;

        if (d->max_spawns <= 0)
            goto zero;
        if (d->spawned < d->max_spawns)
            goto zero;
        if (last == 0)
            goto zero;
        if (SPAWN_KIND(last) != d->kind)
            goto one;
        if (SPAWN_HEALTH(last) != 0)
            goto zero;
    }
one:
    *data = 1;
    goto ret1;
zero:
    *data = 0;
    goto ret1;
do12:
    list = d->list;
    for (i = 0; i < d->list_count; i++) {
        if (list[i]) {
            if (d->mode)
                actor_send_message(list[i], actor, 0x12, 0, 0);
            else
                actor_send_message(list[i], actor, 0x12, 1, 0);
        }
    }
    if (d->mode == 0)
        goto common;
ret1:
    return 1;
common:
    return scriptent_use_message(actor, a1, message, data, reply);
}
