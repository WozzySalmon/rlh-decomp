/* door_spawn_message 0x101788: UNCHECKED (match_check.py: NO MATCH, 59 words differ, ours 111 words, original 111;
 * the branches and blocks are
 * the same; the saved registers of the parameters differ: the original keeps
 * actor in s4, message in s3, data in s5, ours actor s5, message s4, data s3). Message handler of the door-spawn entity (kind 62).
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
        if (!trigger_get(d->flag_a)) {
            *data = 0;
        } else if (!trigger_get(d->flag_b)) {
            *data = 0;
        } else if (trigger_get(d->flag_blocked)) {
            *data = 0;
        } else if (d->count < d->max_count) {
            int used = d->count + 1;

            *data = 1;
            d->count = used;
            if (!(used < d->max_count))
                d->timer = (float)d->period + 1.0f;
        } else {
            *data = 0;
        }
        return 1;
    case MSG_DELETE: {
        Actor **p = d->list;
        int i;

        for (i = 0; i < d->list_count; i++, p++) {
            if (*p)
                send_message(*p, actor, MSG_DELETE, 1, 0);
        }
        break;
    }
    case 121: {
        Actor **p = d->list;
        int i;

        for (i = d->list_count; i > 0; i--, p++) {
            if (*p == (Actor *)data)
                *p = 0;
        }
        return 1;
    }
    }
    return scriptent_use_message(actor, (int)sender, message, data, reply);
}
