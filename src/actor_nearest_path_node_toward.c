/* actor_nearest_path_node_toward 0x196638: the path node to walk to from
 * one actor's position toward another's, in the creatures' group (-2),
 * within the first actor's reach. */
#include "path.h"

PathNode *actor_nearest_path_node_toward(Actor *from, Actor *to)
{
    RwV3d *p = &from->pos;
    RwV3d *q;

    if (from->attach)
        p = actor_target_position(from->attach);
    q = &to->pos;
    if (to->attach)
        q = actor_target_position(to->attach);
    return path_node_run_actions2(p, q, -2, ACTOR_REACH(from));
}
