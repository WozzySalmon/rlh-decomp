/* actor_query_set_field_28 0x196f70: Stores the type filter. */
#include "actor.h"

void actor_query_set_field_28(ActorQuery *query, int value)
{
    query->type = value;
}
