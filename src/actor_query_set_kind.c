/* actor_query_set_kind 0x196f68: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Stores the kind filter. */
#include "actor.h"

void actor_query_set_kind(ActorQuery *query, int value)
{
    query->kind = value;
}
