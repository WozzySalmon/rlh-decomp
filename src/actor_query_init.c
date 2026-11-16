/* actor_query_init 0x196e90: starts an actor search at a centre with a radius and a cone angle (degrees, wrapped
 * into 0..360); every filter is cleared. */
#include "actor.h"

void actor_query_init(ActorQuery *query, int a1, RwV3d *centre, float radius, float cone)
{
    query->viewer = (Actor *)a1;
    query->centre = *centre;
    query->radius = radius;
    query->cone = cone;
    if (cone < 0.0f) {
        do
            cone += 360.0f;
        while (cone < 0.0f);
        query->cone = cone;
    }
    if (query->cone >= 360.0f) {
        float c = query->cone;
        float d;
        do {
            d = c - 360.0f;
            c = d;
        } while (d >= 360.0f);
        query->cone = d;
    }
    query->options = 0;
    query->kind = 0;
    query->kind_excluded = 0;
    query->type = 0;
    query->type_excluded = 0;
    query->class_any = 0;
    query->class_none = 0;
    query->current = 0;
    query->skip = 0;
}
