/* weapon_alert_noise 0x145ff0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, declared centre
 * before the query so the query sits at sp+16 and its address is held in s1, as the original's frame does).
 * Sends message 0x4c (a noise) with the
 * radius to every actor of the type-4 filter within `radius` of the
 * weapon's holder position (360 degree cone). */
#include "weapon.h"
#include "actor.h"


void weapon_alert_noise(Weapon *weapon, float radius)
{
    Actor *actor = &weapon->actor;
    RwV3d centre, *p;
    ActorQuery query;
    Actor *target;

    if (actor->attach)
        p = actor_target_position(actor->attach);
    else
        p = &actor->pos;
    centre.x = p->x;
    centre.y = p->y;
    centre.z = p->z;
    actor_query_init_ret(&query, 0, &centre, radius, 360.0f);
    actor_query_set_filter(&query, 4);
    while ((target = actor_query_iterate(&query)) != 0)
        actor_send_message(target, actor, 0x4c, (int)&radius, 0);
}
