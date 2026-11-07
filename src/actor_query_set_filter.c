/* actor_query_set_filter 0x196f78: stores the class filter (class_flags must share a bit). */
#include "actor.h"

void actor_query_set_filter(ActorQuery *query, int value)
{
    query->class_any = value;
}
