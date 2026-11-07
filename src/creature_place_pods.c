/* creature_place_pods 0x12c018: releases each of a scout spawner's four pods onto its host creature (scout_pod_place), then clears the host's owner link and the spawner's host. */
#include "scout.h"
#include "creature_update.h"

void creature_place_pods(Actor *owner)
{
    ScoutSpawnerData *data = SCOUT_SPAWNER_DATA(owner);
    int i;

    for (i = 0; i < 4; i++) {
        if (data->pod[i])
            scout_pod_place(data->pod[i], data->host);
    }
    data->host->owner = 0;      /* no null test in the original */
    data->host = 0;
}
