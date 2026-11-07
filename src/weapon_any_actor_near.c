/* weapon_any_actor_near 0x14b548: whether an actor of the class filter (3 when owner_is_kind7, else 4)
 * is within `radius` of `position`; an actor whose feet are below position is measured from the
 * higher of its feet plus its height and position's height, so a tall one counts level (verified). */
#include "ammo.h"
#include "actor.h"

int weapon_any_actor_near(RwV3d *position, int owner_is_kind7, float radius)
{
    ActorQuery query;
    Actor *other;
    int found = 0;

    actor_query_init_ret(&query, 0, position, radius, 360.0f);
    if (owner_is_kind7)
        actor_query_set_filter(&query, 3);
    else
        actor_query_set_filter(&query, 4);
    actor_query_set_options(&query, 1);
    while ((other = actor_query_iterate(&query)) != 0 && !found) {
        RwV3d *p = other->attach ? actor_target_position(other->attach) : &other->pos;
        RwV3d a, b;
        float y = p->y;

        a.x = p->x;
        a.z = p->z;
        if (p->y < position->y) {
            float top = p->y + other->height;

            y = top < position->y ? top : position->y;
        }
        a.y = y;
        b = *position;
        found = vu0_distance(&a, &b) <= radius;
    }
    return found;
}
