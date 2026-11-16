/* actor_query_set_field_24 0x196f88: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Stores the excluded kind. */
#include "actor.h"

void actor_query_set_field_24(ActorQuery *query, int value)
{
    query->kind_excluded = value;
}
