/* actor_query_set_options 0x197438: stores the option bits. */
#include "actor.h"

void actor_query_set_options(ActorQuery *query, unsigned int value)
{
    query->options = value;
}
