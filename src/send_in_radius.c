/* send_in_radius 0x18feb8: sends a message to every actor of query class 10 within `radius` of the source (and a cone of cone_units x 360/2048 degrees; 0 is none) except the source's own and those attached to it; returns how many were sent to. */
#include "actor_update.h"

#define QUERY_CLASS_SENDABLE 10   /* actor_query_set_field_24's value (verified; meaning open) */

int send_in_radius(Actor *source, int message, int data, int cone_units, void *reply, float radius)
{
    ActorQuery query;
    Actor *actor;
    int count = 0;

    actor_query_around(&query, source, radius, (float)(cone_units * 0x168) * 0.00048828125f);
    actor_query_set_field_24(&query, QUERY_CLASS_SENDABLE);
    while ((actor = actor_query_iterate(&query)) != 0) {
        Actor *owner = actor->owner;
        void *attach = actor->attach;
        Actor *parent = attach ? *(Actor **)((char *)attach + 0x10) : 0;

        if (owner == source)
            continue;
        if (parent == source)
            continue;
        count++;
        actor_send_message(actor, source, message, data, reply);
    }
    return count;
}
