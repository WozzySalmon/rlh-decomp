/* actor_query_init_ret 0x196e68: actor_query_init, returning the query. */
#include "actor.h"

ActorQuery *actor_query_init_ret(ActorQuery *query, int a1, RwV3d *centre, float radius, float cone)
{
    actor_query_init(query, a1, centre, radius, cone);
    return query;
}
