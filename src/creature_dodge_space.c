/* creature_dodge_space 0x1172c8: byte for byte the original's (match_check.py: MATCH, 2026-11-16, the direction is
 * negated through three float locals declared in each arm, so the loads batch and the two arms' end.y stores merge
 * into the one store the else arm keeps).
 * Whether a dodge of `distance` along the
 * creature's negated back axis, from point `base`, is free: the line from
 * the creature to that point is clear of walls and of actors in the
 * categories 39 (the creature ignored). */
#include "creature.h"
#include "collision.h"

int creature_dodge_space(Creature *creature, RwV3d *base, float distance)
{
    RwV3d start, step, end;
    SegmentQuery query;
    RwV3d *p;

    p = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
    start.x = p->x;
    start.y = p->y;
    start.z = p->z;
    /* The direction is the negated back axis, written into the end point's
     * record: each arm negates through three float locals of its own, so the
     * loads batch as the original's do, and the two arms' end.y stores (the
     * same register) end up one store the second arm shares. */
    if (creature->attach) {
        float nx, ny, nz;
        p = path_point_position(creature->attach);
        nx = p->x;
        ny = p->y;
        nz = p->z;
        end.x = -nx;
        end.y = -ny;
        end.z = -nz;
    } else {
        float nx, ny, nz;
        p = &creature->back_axis;
        nx = p->x;
        ny = p->y;
        nz = p->z;
        end.x = -nx;
        end.y = -ny;
        end.z = -nz;
    }
    step.x = distance * end.x;
    step.y = distance * end.y;
    step.z = distance * end.z;
    end.x = base->x + step.x;
    end.y = base->y + step.y;
    end.z = base->z + step.z;
    if (collision_line_clear(&start, &end)) {
        segment_query_init(&query, &start, &end);
        segment_query_set_categories(&query, 39);
        segment_query_set_ignore(&query, creature);
        return actor_segment_iterate(&query) == 0;
    }
    return 0;
}
