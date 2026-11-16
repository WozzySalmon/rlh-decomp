/* actor_nearest_path_node_toward 0x196638: byte for byte the original's (match_check.py: MATCH, 2026-11-12, both
 * pointers written as an if/else of two arms, which is what gives the original's branch round a jr-free join (the
 * init-then-override form folded the else arm into the delay slot)).
 * The path node to walk to from
 * one actor's position toward another's, in the creatures' group (-2),
 * within the first actor's reach. */
#include "path.h"

PathNode *actor_nearest_path_node_toward(Actor *from, Actor *to)
{
    RwV3d *p;
    RwV3d *q;

    if (from->attach)
        p = actor_target_position(from->attach);
    else
        p = &from->pos;
    if (to->attach)
        q = actor_target_position(to->attach);
    else
        q = &to->pos;
    return path_node_run_actions2(p, q, -2, ACTOR_REACH(from));
}
