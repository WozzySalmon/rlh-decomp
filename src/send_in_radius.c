/* send_in_radius 0x18feb8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the owner test
 * comes first and the attach and parent locals are declared inside the loop body).
 * Sends a message to every actor of query class 10
 * within `radius` of the source (and a cone of cone_units x 360/2048
 * degrees; 0 is none) except the source's own and those attached to it;
 * returns how many were sent to. The owner test comes before `attach` and
 * `parent` are read, and those are declared inside the loop body, as the
 * original reads them (attach only after the owner test). */
#include "actor_update.h"
#include "attach.h"

#define QUERY_CLASS_SENDABLE 10   /* actor_query_set_field_24's value (verified; meaning open) */

int send_in_radius(Actor *source, int message, int data, int cone_units, void *reply, float radius)
{
    ActorQuery query;
    Actor *actor;
    int count = 0;

    actor_query_around(&query, source, radius, (float)(cone_units * 0x168) * 0.00048828125f);
    actor_query_set_field_24(&query, QUERY_CLASS_SENDABLE);
    while ((actor = actor_query_iterate(&query)) != 0) {
        void *attach;
        Actor *parent;

        if (actor->owner == source)
            continue;
        attach = actor->attach;
        parent = attach ? ((Attach *)attach)->parent : 0;
        if (parent == source)
            continue;
        count++;
        actor_send_message(actor, source, message, data, reply);
    }
    return count;
}
