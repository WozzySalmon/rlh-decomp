/* actor_send_to_nearby 0x1903b8: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * send_to_kind_in_radius but the query's field +0x28 (a type, actor_query_set_field_28) is set instead of its kind
 * filter; returns how many got it. */
#include "actor_update.h"

int actor_send_to_nearby(Actor *source, int message, int data, int type, void *reply, float radius)
{
    ActorQuery query;
    Actor *actor;
    int count = 0;

    actor_query_around(&query, source, radius, 0.0f);
    actor_query_set_field_28(&query, type);
    while ((actor = actor_query_iterate(&query)) != 0) {
        count++;
        actor_send_message(actor, source, message, data, reply);
    }
    return count;
}
