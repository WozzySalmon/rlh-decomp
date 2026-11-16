/* send_to_kind_in_radius 0x190308: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Sends a message to every actor of `kind` within `radius` of the source; returns how many got it. */
#include "actor_update.h"

int send_to_kind_in_radius(Actor *source, int message, int data, int kind, void *reply, float radius)
{
    ActorQuery query;
    Actor *actor;
    int count = 0;

    actor_query_around(&query, source, radius, 0.0f);
    actor_query_set_kind(&query, kind);
    while ((actor = actor_query_iterate(&query)) != 0) {
        count++;
        actor_send_message(actor, source, message, data, reply);
    }
    return count;
}
