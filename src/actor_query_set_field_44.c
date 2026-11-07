/* actor_query_set_field_44 0x196f80: stores the one more actor the search skips (verified). */
#include "actor.h"

void actor_query_set_field_44(ActorQuery *query, Actor *skip)
{
    query->skip = skip;
}
