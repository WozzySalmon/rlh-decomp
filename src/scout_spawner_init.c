/* scout_spawner_init 0x12b670: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Starts a scout-pod spawner (verified): running, its release timer set to the release delay, no pods, no host,
 * nothing released. The statement order is the reverse of the stores' order in the original: GCC puts the last store
 * of the group first. */
#include "scout.h"

void scout_spawner_init(Actor *actor)
{
    ScoutSpawnerData *d = SCOUT_SPAWNER_DATA(actor);

    d->running = 1;
    d->release_timer = d->release_delay;
    d->pods_live = 0;
    d->pod[0] = 0;
    d->pod[1] = 0;
    d->pod[2] = 0;
    d->pod[3] = 0;
    d->pod_age[0] = 0.0f;
    d->pod_age[1] = 0.0f;
    d->pod_age[2] = 0.0f;
    d->pod_age[3] = 0.0f;
    d->host = 0;
    d->released = 0;
}
