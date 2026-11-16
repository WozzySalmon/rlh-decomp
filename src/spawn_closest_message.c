/* spawn_closest_message 0x1049b8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the
 * set_one, set_zero and handled blocks are labels reached by goto (the compiler copies the shared set_zero store
 * into the annulled branch delays), the last actor is read once into a local, and the 0x12 loop hoists d->list).
 * Message handler of the spawn-closest entity.
 * 0x72: has it finished spawning? *data = 1 when it has a spawn limit, has made them all, and its last spawn is
 * still the kind it wants and is dead; otherwise *data = 0. Answers 1.
 * 0x12: sends 0x12 to every listed actor, with 0 as its data when d->mode is set and 1 when it is clear. Answers
 * 1, and with mode clear it also leaves the message to the entity's usual handler below.
 * Any other message goes to the usual handler, scriptent_use_message.
 * The cases are in the original's order, 0x72 first. The four labels are needed for the match: an if/else chain
 * with its own stores differs by 23 words, a return 1 in each arm by 75, and a second copy of the tail call by 4
 * (2026-11-16). */
#include "spawner.h"

int spawn_closest_message(Actor *actor, int a1, int message, int *data, int *reply)
{
    SpawnClosestData *d = SPAWN_CLOSEST_DATA(actor);
    Actor **list;
    int i;

    switch (message) {
    case MSG_QUERY_STATE: {
        Actor *last = d->last;

        if (d->max_spawns <= 0 || d->spawned < d->max_spawns || last == 0)
            goto set_zero;
        if (SPAWN_KIND(last) != d->kind)
            goto set_one;
        if (SPAWN_HEALTH(last) != 0)
            goto set_zero;
    set_one:
        *data = 1;
        goto handled;
    set_zero:
        *data = 0;
        goto handled;
    }
    case MSG_DELETE:
        list = d->list;
        for (i = 0; i < d->list_count; i++) {
            if (list[i]) {
                if (d->mode)
                    actor_send_message(list[i], actor, MSG_DELETE, 0, 0);
                else
                    actor_send_message(list[i], actor, MSG_DELETE, 1, 0);
            }
        }
        if (d->mode == 0)
            goto common;
    handled:
        return 1;
    }
common:
    return scriptent_use_message(actor, a1, message, data, reply);
}
