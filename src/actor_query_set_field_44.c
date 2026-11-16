/* actor_query_set_field_44 0x196f80: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Stores the one more actor the search skips (verified). */
#include "actor.h"

void actor_query_set_field_44(ActorQuery *query, Actor *skip)
{
    query->skip = skip;
}
