/* actor_query_set_field_28 0x196f70: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Stores the type filter. */
#include "actor.h"

void actor_query_set_field_28(ActorQuery *query, int value)
{
    query->type = value;
}
