/* scout_spawner_update 0x12c098: the scout-pod spawner. On its first update it finds its host creature and takes ownership of it; with no host and no pods left it deletes itself. While its trigger is set it makes and grows one pod per slot on the host (slots 0 and 1 on joint 0x446, 2 and 3 on joint 0xf) and, once running, each release_delay picks a random fully grown pod, gives it its landing node and releases it (scout_pod_place) until release_total are out. */
#include "scout.h"
#include "trigger.h"
#include "rand.h"
#include "weapon.h"

void scout_spawner_update(Actor *actor)
{
    ScoutSpawnerData *d = SCOUT_SPAWNER_DATA(actor);
    Actor *host;
    int slot, mask, r;
    Creature *pod;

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
    host = d->host;
    if (host == 0)
        return;

    for (slot = 0; slot < 4; slot++) {
        if (d->pod[slot] == 0) {
            d->pod[slot] = scout_pod_create(d->host, d->pod_decl, slot);
            d->pod_age[slot] = 0.0f;
            attach_to_joint(d->host, (Actor *)d->pod[slot], slot < 2 ? 0x446 : 0xf);
        } else {
            scout_pod_grow(actor, d->pod[slot], &d->pod_age[slot], d->host->model_scale);
        }
    }

    if (d->running == 0)
        return;
    d->release_timer -= 0.033333335f;
    if (!(d->release_timer <= 0.0f))
        return;
    if (!(d->pods_live < d->max_live))
        return;
    mask = 0;
    for (slot = 0; slot < 4; slot++) {
        if (d->grow_time < d->pod_age[slot])
            mask += 1 << slot;
    }
    if (mask <= 0)
        return;
    d->release_timer = d->release_delay;
    do {
        r = rand_short() & 3;
    } while (((mask >> r) & 1) == 0);
    pod = d->pod[r];
    d->pod[r] = 0;
    pod->field_18c = d->land_node[r];
    scout_pod_place(pod, d->host);
    d->released++;
    ((Actor *)pod)->owner = actor;
    if (!(d->released < d->release_total))
        d->running = 0;
}
