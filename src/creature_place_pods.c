/* creature_place_pods 0x12c018: byte for byte the original's (match_check.py: MATCH, 2026-12-25, since the four pod
 * calls are written out one by one, and Actor.owner and ScoutSpawnerData.host are declared with the same type: this
 * compiler keeps two stores in order only when their types are the same, and takes `Actor *' and `struct Actor *' for two).
 * Releases each of a scout spawner's four pods onto its host creature (scout_pod_place), then clears the host's
 * owner link and the spawner's host. */
#include "scout.h"
#include "creature_update.h"

void creature_place_pods(Actor *owner)
{
    ScoutSpawnerData *data = SCOUT_SPAWNER_DATA(owner);

    if (data->pod[0])
        scout_pod_place(data->pod[0], data->host);
    if (data->pod[1])
        scout_pod_place(data->pod[1], data->host);
    if (data->pod[2])
        scout_pod_place(data->pod[2], data->host);
    if (data->pod[3])
        scout_pod_place(data->pod[3], data->host);
    data->host->owner = 0;       /* no null test in the original */
    data->host = 0;
}
