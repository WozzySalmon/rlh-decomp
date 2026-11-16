/* actor_strafe_around 0x19a110: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * picks a move point and moves toward or away from it by mode (a3). The point is the
 * target's position when the target has not moved since its last position (+0xe0), else a point ahead of the target
 * by half the distance between the two; it is stored in the actor's move target (+0x280; verified). Mode 0 turns
 * toward the point (actor_turn_toward_point, 1), 1 walks until `radius` (actor_walk_until_distance), 2 keeps away
 * (actor_keep_away); any other mode returns 0 (verified shape; roles inferred, no known callers). */
#include "npc.h"
#include "path.h"
#include "camera_actor.h"

static __inline__ int vec_equal(RwV3d *a, RwV3d *b)
{
    int equal = 0;

    if (a->x == b->x)
        if (a->y == b->y)
            if (a->z == b->z)
                equal = 1;
    return equal;
}

int actor_strafe_around(Actor *actor, Actor *target, float radius, int a3)
{
    RwV3d *tp;
    RwV3d *mine;
    RwV3d *there;
    int same;

    tp = target->attach ? actor_target_position(target->attach) : &target->pos;
    same = vec_equal(tp, &target->last_pos);
    if (same) {
        tp = target->attach ? actor_target_position(target->attach) : &target->pos;
        there = &((Npc *)actor)->move_target;
        there->x = tp->x;
        there->y = tp->y;
        there->z = tp->z;
    } else {
        mine = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        tp = target->attach ? actor_target_position(target->attach) : &target->pos;
        there = &((Npc *)actor)->move_target;
        actor_point_ahead(there, target, vec3_distance(mine, tp) * 0.5f);
    }
    if (a3 == 0)
        return actor_turn_toward_point(actor, there, 1);
    if (a3 == 1)
        return actor_walk_until_distance(actor, there, radius);
    if (a3 == 2)
        return actor_keep_away(actor, there, radius);
    return 0;
}
