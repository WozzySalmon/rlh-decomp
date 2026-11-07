/* boss_far_point_from_target 0x1074f0: a path point of the ambush group
 * that is clear and farthest from `target`, into `out`; the target's own
 * position when there is none. Returns out (verified). */
#include "boss.h"
#include "creature_update.h"

RwV3d *boss_far_point_from_target(RwV3d *out, Actor *target)
{
    RwV3d from, *p, *r;

    p = target->attach ? actor_target_position(target->attach) : &target->pos;
    from.x = p->x; from.y = p->y; from.z = p->z;
    r = path_farthest_clear_point(&from, boss_ambush_group);
    if (!r)
        r = target->attach ? actor_target_position(target->attach) : &target->pos;
    out->x = r->x; out->y = r->y; out->z = r->z;
    return out;
}
