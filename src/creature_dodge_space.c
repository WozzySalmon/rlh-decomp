/* creature_dodge_space 0x1172c8: whether a dodge of `distance` along the
 * creature's negated back axis, from point `base`, is free: the line from
 * the creature to that point is clear of walls and of actors in the
 * categories 39 (the creature ignored). */
#include "creature.h"
#include "collision.h"

int creature_dodge_space(Creature *creature, RwV3d *base, float distance)
{
    RwV3d start, dir, end, step;
    SegmentQuery query;
    RwV3d *p;

    p = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
    start.x = p->x;
    start.y = p->y;
    start.z = p->z;
    if (creature->attach) {
        p = path_point_position(creature->attach);
        dir.x = -p->x;
        dir.z = -p->z;
        dir.y = -p->y;
    } else {
        dir.x = -creature->back_axis.x;
        dir.z = -creature->back_axis.z;
        dir.y = -creature->back_axis.y;
    }
    step.x = distance * dir.x;
    step.y = distance * dir.y;
    step.z = distance * dir.z;
    end.x = base->x + step.x;
    end.y = base->y + step.y;
    end.z = base->z + step.z;
    if (!collision_line_clear(&start, &end))
        return 0;
    segment_query_init(&query, &start, &end);
    segment_query_set_categories(&query, 39);
    segment_query_set_ignore(&query, creature);
    return actor_segment_iterate(&query) == 0;
}
