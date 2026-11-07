/* weapon_alert_noise 0x145ff0: sends message 0x4c (a noise) with the
 * radius to every actor of the type-4 filter within `radius` of the
 * weapon's holder position (360 degree cone). */
#include "weapon.h"

RwV3d *actor_target_position(void *target);   /* 0x1929b8 */

void weapon_alert_noise(Weapon *weapon, float radius)
{
    Actor *actor = &weapon->actor;
    ActorQuery query;
    RwV3d centre, *p;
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
