/* actor_query_set_filter 0x196f78: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Stores the class filter (class_flags must share a bit). */
#include "actor.h"

void actor_query_set_filter(ActorQuery *query, int value)
{
    query->class_any = value;
}
