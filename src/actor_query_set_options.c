/* actor_query_set_options 0x197438: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Stores the option bits. */
#include "actor.h"

void actor_query_set_options(ActorQuery *query, unsigned int value)
{
    query->options = value;
}
