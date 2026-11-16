/* door_spawn_update 0x101550: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Update of the door-spawn entity (kind 62). The spawn actor is shown
 * (flags 0xc cleared) while both triggers are set, else hidden. Runs door_spawn_setup while the actor's flag 2 is
 * set. While the timer is above the period it waits for every listed actor to answer message 0x72 (114) with a
 * nonzero value, then sends the spawn message 0x26 (38), clears its flag 0x80000 and sets the timer to the period.
 * Otherwise a running timer falls by 1/30 per update; at zero or less the use count is cleared and the spawn is sent
 * 0x26 with 5000 and gets flag 0x80000; above zero, a spawn in CREATURE_STATE_DEAD_FADE sets the output trigger and gets
 * message 0x12 (18, delete) itself and the entity too. Last it runs scriptent_update_common (verified:
 * disassembly; roles inferred). */
#include "scriptent.h"
#include "creature.h"   /* CREATURE_STATE_DEAD_FADE */

/* See door_spawn_setup.c: the original treats actor_send_message as returning nothing here. */
#define send_message ((void (*)(Actor *, Actor *, int, int, void *))actor_send_message)

void door_spawn_update(Actor *actor)
{
    DoorSpawnData *d = DOOR_SPAWN(actor);
    Actor **list = d->list;
    int all;
    int i;

    if (!trigger_get(d->flag_a) || !trigger_get(d->flag_b)) {
        if (d->spawn)
            d->spawn->flags |= 0xc;
    } else {
        if (d->spawn)
            d->spawn->flags &= ~0xc;
    }
    if (actor->flags & 2)
        door_spawn_setup(actor);
    if ((float)d->period < d->timer) {
        all = 1;
        for (i = 0; i < d->list_count; i++) {
            int answer = 0;

            send_message(list[i], actor, MSG_QUERY_STATE, (int)&answer, 0);
            if (!answer)
                all = 0;
        }
        if (all) {
            send_message(d->spawn, actor, MSG_SET_ARMOR, 0, 0);
            d->spawn->flags &= ~0x80000;
            d->timer = (float)d->period;
        }
    } else if (d->timer != 0.0f) {
        d->timer = d->timer - 0.033333335f;
        if (d->timer <= 0.0f) {
            d->count = 0;
            d->timer = 0.0f;
            send_message(d->spawn, actor, MSG_SET_ARMOR, 5000, 0);
            d->spawn->flags |= 0x80000;
        } else if (d->spawn && ACTOR_STATE(d->spawn) == CREATURE_STATE_DEAD_FADE) {
            trigger_set(d->output_trigger, 1);
            send_message(d->spawn, actor, MSG_DELETE, 0, 0);
            send_message(actor, actor, MSG_DELETE, 0, 0);
        }
    }
    scriptent_update_common(actor);
}
