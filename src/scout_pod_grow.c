/* scout_pod_grow 0x12bc58: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the grow time is
 * read after the age is added and the model table is copied to a local inside the expression).
 * Ages a pod by 1/30 s and scales it to its model group's scale over the spawner's grow time (fraction capped at
 * 1), divided by the host's scale. The export's range also holds scout_pod_destroy (0x12bcc0), written below. */
#include "scout.h"

void scout_pod_grow(Actor *spawner, Creature *pod, float *age, float host_scale)
{
    float frac = 1.0f;
    ModelRecord *records;
    float grow;

    *age += 0.033333335f;
    grow = SCOUT_SPAWNER_DATA(spawner)->grow_time;
    if (!(grow < *age))
        frac = *age / grow;
    /* nudge: the model table's address is copied into a local inside the expression, and the grow time is read after
       the age is added (the original's order of loads) */
    pod->model_scale = (records = model_records)[pod->anim->group].scale / host_scale * frac;
}

/* scout_pod_destroy 0x12bcc0 (no export entry: the export folds it into scout_pod_grow's range, so it is written
 * here, right after it, and compared as part of it). The destroy hook scout_pod_place gives a pod: when its owner
 * is a spawner (kind 3), takes one off the owner's pods_live; then deletes the creature, a jump to creature_delete
 * (verified from the words). */
void scout_pod_destroy(Actor *pod)
{
    Actor *owner = pod->owner;
    ScoutSpawnerData *data;

    if (owner && owner->kind == 3) {
        data = SCOUT_SPAWNER_DATA(owner);
        data->pods_live--;
    }
    creature_delete((Creature *)pod);
}
