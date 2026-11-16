/* spawn_closest_spawn 0x104228: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the
 * distance is a macro that pastes the actor in (six position reads per distance), the two seed slots are filled by
 * a counting-up loop, the coin flip keeps its rand() draw in a named local with best[0] in the else arm, and the
 * two tail tests are inverted (chosen != 0, last != 0)).
 * Asks one listed actor to spawn (message 1): a random one, or one of the two nearest the player (random between
 * them when the second is under 100 squared units away); remembers what it made. */
#include "spawner.h"
#include "system.h"


/* Where an actor is: the position of the actor it is attached to, or its own (verified). */
static inline RwV3d *position_of(Actor *a)
{
    return a->attach ? actor_target_position(a->attach) : &a->pos;
}

#define SQUARE(v) ((v) * (v))

/* The squared distance from a to the controlled actor (verified). A macro, not a function: the original pastes the
 * actor in six times, so each of the six position lookups reads it again (six `lw`s per distance in the original's
 * code); given as a function's argument it is read once and the whole block comes out different. */
#define DISTANCE_TO_PLAYER(a) (SQUARE(position_of(a)->x - position_of(controlled_actor)->x) \
                             + SQUARE(position_of(a)->y - position_of(controlled_actor)->y) \
                             + SQUARE(position_of(a)->z - position_of(controlled_actor)->z))

void spawn_closest_spawn(Actor *actor)
{
    SpawnClosestData *d = SPAWN_CLOSEST_DATA(actor);
    Actor **list = d->list;
    Actor *chosen;
    int i;

    if (d->pick_random == 0) {
        float dist[2];
        Actor *best[2];

        /* Both slots start as the first entry (verified); the original's loop counts down over an upward walk. */
        for (i = 0; i < 2; i++) {
            dist[i] = DISTANCE_TO_PLAYER(list[0]);
            best[i] = list[0];
        }
        for (i = 0; i < d->list_count; i++) {
            float dd = DISTANCE_TO_PLAYER(list[i]);

            if (dd < dist[0]) {
                dist[1] = dist[0];
                best[1] = best[0];
                dist[0] = dd;
                best[0] = list[i];
            } else if (dd < dist[1]) {
                best[1] = list[i];
                dist[1] = dd;
            }
        }
        /* Under 100 squared units apart, a coin flip between the two; otherwise the nearest. The draw in a named
         * local, and best[0] in the else arm, are the original's code (both verified by the byte match). */
        if (dist[1] < 100.0f) {
            int k = rand() % 2;

            chosen = best[k];
        } else {
            chosen = best[0];
        }
    } else {
        chosen = list[rand() % d->list_count];
    }
    if (chosen != 0) {
        actor_send_message(chosen, actor, MSG_START, 0, &d->last);
        if (d->last != 0) {
            d->kind = SPAWN_KIND(d->last);
            d->spawned++;
        } else {
            d->kind = 0;
        }
    } else {
        d->last = 0;
        d->kind = 0;
    }
}
