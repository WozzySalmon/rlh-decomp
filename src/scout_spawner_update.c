/* scout_spawner_update 0x12c098: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the four
 * pod slots and the mask's four tests are written out as the original has them (an unrolled loop is not), the
 * land-node store stands in each case arm so cc1's cross-jumping shares one copy after the compare tree, and mask
 * += keeps the original's addiu).
 * The scout-pod spawner. On its first update it finds its host creature and takes ownership of it; with no host
 * and no pods left it deletes itself. While its trigger is set it makes and grows one pod per slot on the host
 * (slots 0 and 1 on joint 0x446, 2 and 3 on joint 0xf) and, once running, each release_delay picks a random fully
 * grown pod, gives it its landing node and releases it (scout_pod_place) until release_total are out. */
#include "scout.h"
#include "trigger.h"
#include "rand.h"
#include "weapon.h"

void scout_spawner_update(Actor *actor)
{
    ScoutSpawnerData *d = SCOUT_SPAWNER_DATA(actor);
    Creature *pod;
    int mask, r, node;

    if (actor->flags & 2) {
        d->host = actor_by_decl_index(d->host_decl);
        if (d->host)
            d->host->owner = actor;
    } else if (d->host == 0 && d->pods_live == 0) {
        actor_delete(actor);
        return;
    }
    if (!trigger_get(d->trigger))
        return;
    if (d->host == 0)
        return;

    if (d->pod[0] == 0) {
        d->pod[0] = scout_pod_create(d->host, d->pod_decl, 0);
        d->pod_age[0] = 0.0f;
        attach_to_joint(d->host, (Actor *)d->pod[0], 0x446);
    } else {
        scout_pod_grow(actor, d->pod[0], &d->pod_age[0], d->host->model_scale);
    }
    if (d->pod[1] == 0) {
        d->pod[1] = scout_pod_create(d->host, d->pod_decl, 1);
        d->pod_age[1] = 0.0f;
        attach_to_joint(d->host, (Actor *)d->pod[1], 0x446);
    } else {
        scout_pod_grow(actor, d->pod[1], &d->pod_age[1], d->host->model_scale);
    }
    if (d->pod[2] == 0) {
        d->pod[2] = scout_pod_create(d->host, d->pod_decl, 2);
        d->pod_age[2] = 0.0f;
        attach_to_joint(d->host, (Actor *)d->pod[2], 0xf);
    } else {
        scout_pod_grow(actor, d->pod[2], &d->pod_age[2], d->host->model_scale);
    }
    if (d->pod[3] == 0) {
        d->pod[3] = scout_pod_create(d->host, d->pod_decl, 3);
        d->pod_age[3] = 0.0f;
        attach_to_joint(d->host, (Actor *)d->pod[3], 0xf);
    } else {
        scout_pod_grow(actor, d->pod[3], &d->pod_age[3], d->host->model_scale);
    }

    if (d->running == 0)
        return;
    d->release_timer -= 0.033333335f;
    if (!(d->release_timer <= 0.0f))
        return;
    if (!(d->pods_live < d->max_live))
        return;
    /* The original writes the four pod slots and the four tests out; the first test loads the pod age before
       the grow time, the other three keep the grow time in a register, so only this one is written that way
       round. mask is added to, not or-ed with: cc1 then emits the original's addiu. */
    mask = 0;
    if (d->pod_age[0] > d->grow_time)
        mask += 1;
    if (d->grow_time < d->pod_age[1])
        mask += 2;
    if (d->grow_time < d->pod_age[2])
        mask += 4;
    if (d->grow_time < d->pod_age[3])
        mask += 8;
    if (mask <= 0)
        return;
    d->release_timer = d->release_delay;
    do {
        r = rand_short() & 3;
    } while (((mask >> r) & 1) == 0);
    switch (r) {
    case 0:
        pod = d->pod[0];
        node = d->land_node[0];
        d->pod[0] = 0;
        pod->route_index = node;
        break;
    case 1:
        pod = d->pod[1];
        node = d->land_node[1];
        d->pod[1] = 0;
        pod->route_index = node;
        break;
    case 2:
        pod = d->pod[2];
        node = d->land_node[2];
        d->pod[2] = 0;
        pod->route_index = node;
        break;
    case 3:
        pod = d->pod[3];
        node = d->land_node[3];
        d->pod[3] = 0;
        pod->route_index = node;
        break;
    }
    scout_pod_place(pod, d->host);
    ((Actor *)pod)->owner = actor;
    d->released++;
    if (!(d->released < d->release_total))
        d->running = 0;
}
