/* trigger_test 0x19e2c0: whether `actor` (at `at`, or its own position)
 * meets every test the trigger has: its flags, its region, its sphere
 * and the actor's view cone. Every test is made before they are combined
 * (verified). The sphere is measured from the trigger's own position,
 * the view cone toward its path point when it has one (verified). */
#include "actor.h"
#include "trigger.h"

#define REGION_TALLEST 1.7f   /* a doubled height over this is used single (known) */

RwV3d *path_point_by_index(int index);
RwV3d *actor_target_position(void *attach);
int region_contains_point(RwV3d *at, int region, float height);
int actor_point_in_facing_cone(Actor *actor, RwV3d *point, int a2, float cone);

int trigger_test(Trigger *trigger, Actor *actor, RwV3d *at)
{
    int by_flags = 0, by_region, by_sphere, by_facing;
    int flags_ok = 0, in_region = 0, in_sphere = 0, facing = 0;
    RwV3d point, *from;
    float distance, height;

    if (trigger->flag_set != TRIGGER_NEVER && trigger->flag_set2 != TRIGGER_NEVER)
        by_flags = trigger->flag_clear != 0;
    by_sphere = trigger->radius > 0.0f;
    by_region = trigger->region != 0;
    by_facing = trigger->facing > 0.0f;
    from = trigger->path_point < 0 ? &trigger->pos : path_point_by_index(trigger->path_point);
    point = *from;
    if (!by_flags && !by_region && !by_sphere && !by_facing)
        return 0;
    if (!at) {
        at = &actor->pos;
        if (actor->attach)
            at = actor_target_position(actor->attach);
    }
    distance = vu0_distance(&trigger->pos, at);
    height = actor->height + actor->height;
    if (REGION_TALLEST < height)
        height = actor->height;
    if (by_flags && trigger_get(trigger->flag_set) && trigger_get(trigger->flag_set2))
        flags_ok = !trigger_get(trigger->flag_clear);
    if (by_region)
        in_region = region_contains_point(at, trigger->region, height) != 0;
    if (by_sphere && distance <= trigger->radius)
        in_sphere = 1;
    if (by_facing)
        facing = actor_point_in_facing_cone(actor, &point, 0, trigger->facing) != 0;
    if (by_flags && !flags_ok)
        return 0;
    if (by_region && !in_region)
        return 0;
    if (by_sphere && !in_sphere)
        return 0;
    if (by_facing && !facing)
        return 0;
    return 1;
}
