/* actor_query_set_kind 0x196f68: Stores the kind filter. */
#include "actor.h"

void actor_query_set_kind(ActorQuery *query, int value)
{
    query->kind = value;
}
