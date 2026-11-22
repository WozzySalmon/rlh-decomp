/* door_spawn_message 0x101788: byte for byte the original's (match_check.py: MATCH, 2026-11-21, combined trigger
 * condition, dropped leftover param copies, non-aliasing *(void **)data store).
 * Message handler of the door-spawn entity (kind 62).
 * 0x77 (119): asks to use it: *data = 0 unless both triggers are set and the blocking one is clear; otherwise
 *   *data = 1 and the use count rises, and when it reaches the maximum the timer is set to the period plus 1.
 * 0x12 (18): sends 0x12 with 1 to every listed actor, then the common handler.
 * 0x79 (121): clears the actor from the list (every slot equal to *data's pointer, `data` itself here).
 * Every message but 0x77 and 0x79 goes on to scriptent_use_message. Returns 1 for 0x77 and 0x79 (verified:
 * disassembly; roles inferred). */
#include "scriptent.h"
#include "gameplay.h"

/* See door_spawn_setup.c: the original treats actor_send_message as returning nothing here. */
#define send_message ((void (*)(Actor *, Actor *, int, int, void *))actor_send_message)

int door_spawn_message(Actor *actor, Actor *sender, int message, int *data, int *reply)
{
    DoorSpawnData *d = DOOR_SPAWN(actor);

    switch (message) {
    case 119:
        if (trigger_get(d->flag_a) && trigger_get(d->flag_b) && !trigger_get(d->flag_blocked)) {
            if (d->count < d->max_count) {
                d->count++;
                /* nudge: a non-int store lets GCC keep d->count and max_count live and schedule *data = 1
                 * before d->count */
                *(void **)data = (void *)1;
                if (d->count >= d->max_count)
                    d->timer = (float)d->period + 1.0f;
            } else {
                *data = 0;
            }
        } else {
            *data = 0;
        }
        return 1;
    case MSG_DELETE: {
        Actor **list = d->list;
        int i;

        for (i = 0; i < d->list_count; i++) {
            if (list[i])
                send_message(list[i], actor, MSG_DELETE, 1, 0);
        }
        break;
    }
    case 121: {
        Actor **list = d->list;
        int i;

        for (i = 0; i < d->list_count; i++) {
            if (list[i] == (Actor *)data)
                list[i] = 0;
        }
        return 1;
    }
    }
    return scriptent_use_message(actor, (int)sender, message, data, reply);
}
