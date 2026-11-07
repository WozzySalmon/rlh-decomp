/* spawn_closest_spawn 0x104228: asks one listed actor to spawn (message 1): a random one, or one of the two nearest the player (random between them when the second is under 100 squared units away); remembers what it made. */
#include "spawner.h"
#include "system.h"

RwV3d *actor_target_position(void *attach);   /* 0x1929b8 */

static RwV3d *position_of(Actor *a)
{
    return a->attach ? actor_target_position(a->attach) : &a->pos;
}

/* The squared distance from a to the controlled actor (verified). */
static float distance_to_player(Actor *a)
{
    float dx = position_of(a)->x - position_of(controlled_actor)->x;
    float dy = position_of(a)->y - position_of(controlled_actor)->y;
    float dz = position_of(a)->z - position_of(controlled_actor)->z;
    return dx * dx + dy * dy + dz * dz;
}

void spawn_closest_spawn(Actor *actor)
{
    SpawnClosestData *d = SPAWN_CLOSEST_DATA(actor);
    Actor **list = d->list;
    Actor *chosen;

    if (d->pick_random == 0) {
        Actor *best[2];
        float dist[2];
        int i;

        /* Both slots start as the first entry (verified). */
        best[0] = best[1] = list[0];
        dist[0] = dist[1] = distance_to_player(list[0]);
        for (i = 0; i < d->list_count; i++) {
            float dd = distance_to_player(list[i]);

            if (dd < dist[0]) {
                dist[1] = dist[0];
                best[1] = best[0];
                best[0] = list[i];
                dist[0] = dd;
            } else if (dd < dist[1]) {
                best[1] = list[i];
                dist[1] = dd;
            }
        }
        chosen = best[0];
        if (dist[1] < 100.0f)
            chosen = best[rand() % 2];
    } else {
        chosen = list[rand() % d->list_count];
    }
    if (chosen == 0) {
        d->last = 0;
        d->kind = 0;
    } else {
        actor_send_message(chosen, actor, 1, 0, &d->last);
        if (d->last == 0) {
            d->kind = 0;
        } else {
            d->spawned++;
            d->kind = SPAWN_KIND(d->last);
        }
    }
}
