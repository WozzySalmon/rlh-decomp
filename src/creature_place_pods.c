/* creature_place_pods 0x12c018: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the four
 * pod calls are written out one by one (no loop), and the two final stores are volatile so their order and the
 * epilogue's loads come out as the original's).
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
    /* nudge: both stores volatile, so GCC keeps the original's order (owner, then host) and loads ra between them */
    ((volatile Actor *)data->host)->owner = 0;      /* no null test in the original */
    *(Actor * volatile *)&data->host = 0;
}
