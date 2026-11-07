/* scout_spawner_message 0x12c3e0: message 1 starts the spawner, 2 stops it, 0x72 answers (data = 1) whether it may be counted: 1 only when stopped and with no pods alive; others are not handled. */
#include "scout.h"

int scout_spawner_message(Actor *actor, Actor *sender, int message, void *data, void *reply)
{
    ScoutSpawnerData *d = SCOUT_SPAWNER_DATA(actor);
    int *word = (int *)data;

    switch (message) {
    case 1:
        d->running = message;
        d->released = 0;
        return 1;
    case 2:
        d->running = 0;
        return 1;
    case 0x72: {
        int v;

        if (*word != 1)
            return 0;
        v = 0;
        if (d->running == 0) {
            v = 1;
            if (d->pods_live)
                v = 0;
        }
        *word = v;
        return 1;
    }
    default:
        return 0;
    }
}
